// atn/RenderSetting_unk.cpp: render settings edited from the debug menu (lbl_8087EFA8) and the
// parameter blocks of the post effects (god ray, rain, haze, shadow, color matrix, gamma) that the
// map parts also load from their csv (file name invented).
#include "atn/GraphicsDevice.h"
#include "atn/RenderSetting_unk.h"
#include "atn/Memory.h"

extern "C" int strcmp(const char* a, const char* b);
extern "C" int sprintf(char* buf, const char* fmt, ...);
extern "C" float fn_800DC288(const char* s); // inferred: string to float
extern "C" int fn_800DC12C(const char* s);    // inferred: string to integer (atoi)

// inferred: debug menu (class unknown): groups, toggles and sliders

#include "atn/Mindows_unk.h" // inferred: the debug menu (lbl_8087EF10; its root at 0x10)

extern "C" atn::GraphicsDevice_unk* lbl_8087EEE0;

extern "C" atn::RenderConfig* lbl_8087EFA8;
atn::RenderConfig* lbl_8087EFA8; // inferred: the instance (.sbss of this unit, 0x8087EFA8)

// inferred: creates the render settings
extern "C" void fn_800B95C4() {
    if (lbl_8087EFA8 == 0) {
        lbl_8087EFA8 = new ((MemoryTag)6, "", "", 0) atn::RenderConfig;
    }
}

// inferred: device and screen size through accessors (always inlined, names invented)
static inline atn::GraphicsDevice_unk* Gd_unk() { atn::GraphicsDevice_unk* d = lbl_8087EEE0; return d; }
static inline int GW_unk(const atn::GraphicsDevice_unk* d) { return d->mWidth; }
static inline int GH_unk(const atn::GraphicsDevice_unk* d) { return d->mHeight; }
// inferred: creates the root group of the debug menu, once (as LensCreateGroup_unk of atn/LensFlare)
static inline atn::MindowsFolder* CreateRoot_unk(atn::MindowsFolder*& handle, const char* name) {
    if (handle == 0 && lbl_8087EF10 != 0) {
        return handle = lbl_8087EF10->mRoot.fn_8008937C(name);
    }
    return 0;
}
// inferred: debug menu of the gamma block (always inlined, name invented). The slider takes the address at a byte offset
// (i * 4): the original keeps that offset in its own register (r27, `add r5, r31, r27; addi r5, r5, 0x3E8`)
static inline void GammaMenu_unk(GammaParams_unk* gamma, atn::MindowsFolder* menu) {
    menu->fn_80087994("Enabled", &gamma->mEnable, 0, 0);
    menu->fn_80087994("Debug", &gamma->mDebug, 0, 0);
    menu->fn_8008771C("Priority", &gamma->mDepth, -10000.0f, 10000.0f, 0.01f, 0, 0);
    menu->fn_8008771C("LUT Scale", &gamma->mIndX, -10000.0f, 10000.0f, 0.01f, 0, 0);
    menu->fn_8008771C("Gamma Scale", &gamma->mIndY, -10000.0f, 10000.0f, 0.01f, 0, 0);
    for (int i = 0; i < 8; i++) {
        char name[256];
        sprintf(name, "Gamma %d", i);
        menu->fn_8008771C(name, (float*)((char*)gamma->mGamma + i * 4), -10.0f, 10.0f, 0.01f, 0, 0);
    }
}
// NONMATCHING: 99.90% (causas8: est 109 -> 3, one store out of place) - closes with the kernel of BloomParam_unk as a
// member with its own constructor (docs/causas8-20261225-parches/atn_RenderSetting_unk-ctor.patch), but that header
// change takes MapTask fn_8049ED90, the constructor of NewTitleTask and the one of Event::Manager off 100%
atn::RenderConfig::RenderConfig()
    : m000(0), m004(0), m008(0), m00C(0), m010(0), m014(0), m018(0), m01C(0), m020(0), m024(0), m028(0), m02C(0),
      m030(0), m034(10), m038(0), m03C(0.0f, 0.0f, 0.0f, 1.0f), m050(0), mDof(),
      m12C(0), m138(1), m13C(0), m140(1), m144(1), m148(0), m14C(0), m150(1), m154(0),
      m158(GW_unk(Gd_unk())), m15C(GH_unk(Gd_unk())), m160(200.0f), m164(-200.0f), m168(200.0f),
      m16C(-200.0f), m170(200.0f), m174(-200.0f), m178(2), m17C(1), m180(10.0f), m184(0), m188(0), m18C(1),
      m190(10.0f), m194(0), m198(0.0f), m19C(500.0f), m1A0(0.6f), m1A4(0.6f), m1A8(0.5f), m1AC(1.0f), m1B0(0.0f),
      m1B4(0), m1B8(200.0f), m1BC(0), m1C0(1.0f), m1C4(5000.0f), m1C8(0), m1CC(2), m1D0(1), m1D4(1),
      m1D8(0.0001f), m1DC(0), m1E0(0), m1E4(0), m1E8(6), m1EC(1000.0f), m1F0(25.0f), m1F4(50.0f),
      m1F8(1.0f, 1.0f, 1.0f), m204(1), m208(0), m224(1), m228(1), m22C(0.0f), m230(0), m234(0), m238(0.0f),
      m23C(0.0f), m240(),
      m2F8(1), m2FC(256.0f), m300(0.5f), m304(0.5f), m308(0), m30C(0), m310(0), m314(320), m318(224), m31C(0),
      m320(0), m398(1), m39C(1), m3A0(1), m3A4(1.0f), m3A8(2), m3D0(0), m3D4(0), m3D8(0.0f), m410(1), m414(0),
      m418(0.5f), m41C(0.5f), m420(0.0f) {
    m20C[0] = 40.0f;
    m20C[1] = 120.0f;
    m20C[2] = 250.0f;
    m20C[3] = 400.0f;
    m20C[4] = 150.0f;
    m220 = 2;
    mDof.mWidth = lbl_8087EEE0->mWidth / 2;
    mDof.mHeight = lbl_8087EEE0->mHeight / 2;
    m04C = CreateRoot_unk(m000, "Render");
    atn::MindowsFolder* g1 = m04C->fn_8008937C("Debug");
    atn::MindowsFolder* g2 = g1->fn_8008937C("VFilter");
    g1->fn_80087994("ScreenShot", &m038, 0, 0);
    g1->fn_80087994("Fps15", &m414, 0, 0);
    g1->fn_800874C8("CacheMode", &m3A8, 0, 2, 1, 0, 0);
    g1->fn_800874C8("Gamma", &m030, 0, 2, 1, 0, 0);
    g1->fn_800874C8("Gamma", &m034, 1, 30, 1, 0, 0);
    g1->fn_8008771C("Camera Near", &m1C0, 1.0f, 10000.0f, 1.0f, 0, 0);
    g1->fn_8008771C("Camera Far", &m1C4, 1.0f, 10000.0f, 1.0f, 0, 0);
    g1->fn_80087994("Deferred", &m398, 0, 0);
    g1->fn_80087994("DeferredSort", &m39C, 0, 0);
    g1->fn_80087994("Material Delta", &m3A0, 0, 0);
    m3AC = 1;
    m3B0[0] = 8;
    m3B0[1] = 8;
    m3B0[2] = 10;
    m3B0[3] = 12;
    m3B0[4] = 10;
    m3B0[5] = 8;
    m3B0[6] = 8;
    m3B0[7] = 64;
    g2->fn_80087994("Filter", &m3AC, 0, 0);
    g2->fn_800874C8("-3", &m3B0[0], 0, 63, 1, 0, 0);
    g2->fn_800874C8("-2", &m3B0[1], 0, 63, 1, 0, 0);
    g2->fn_800874C8("-1", &m3B0[2], 0, 63, 1, 0, 0);
    g2->fn_800874C8(" 0", &m3B0[3], 0, 63, 1, 0, 0);
    g2->fn_800874C8(" 1", &m3B0[4], 0, 63, 1, 0, 0);
    g2->fn_800874C8(" 2", &m3B0[5], 0, 63, 1, 0, 0);
    g2->fn_800874C8(" 3", &m3B0[6], 0, 63, 1, 0, 0);
    g2->fn_800874C8("SUM", &m3B0[7], 0, 999, 1, 0, 0);
    g1->fn_80087994("View Reflection", &m308, 0, 0);
    g1->fn_80087994("View Mask", &m31C, 0, 0);
    g1->fn_80087994("View Mask Full", &m320, 0, 0);
    g1->fn_80087994("Disable LightMap", &m028, 0, 0);
    g1->fn_80087994("Disable Fog", &m02C, 0, 0);
    g1->fn_80087994("Simple Shaders", &m050, 0, 0);
    g1->fn_80087994("Delta Shader", &m204, 0, 0);
    g1->fn_80087994("DrawLight", &m004, 0, 0);
    g1->fn_80087994("Force Lighting Off", &m208, 0, 0);
    g1->fn_80087994("UnuseModelFrustum", &m008, 0, 0);
    g1->fn_80087994("Show GPU Info", &m1C8, 0, 0);
    g1->fn_800874C8("GPU Info Depth", &m1CC, 0, 10, 1, 0, 0);
    g1->fn_80087994("DrawModelBone", &m00C, 0, 0);
    g1->fn_80087994("DrawModelBounding", &m010, 0, 0);
    g1->fn_80087994("ModelDrawOff", &m014, 0, 0);
    g1->fn_80087994("DrawSafeArea", &m018, 0, 0);
    g1->fn_80087994("Draw4:3Area", &m01C, 0, 0);
    g1->fn_80087994("Wireframe", &m020, 0, 0);
    g1->fn_8008771C("FrameSpeed", &m3A4, 0.1f, 100.0f, 0.1f, 0, 0);
    atn::MindowsFolder* g3 = m04C->fn_8008937C("PostFX");
    atn::MindowsFolder* g4 = m04C->fn_8008937C("Textures");
    g4->fn_80087994("Force No Mips", &m230, 0, 0);
    g4->fn_80087994("Show Mips", &m234, 0, 0);
    g4->fn_800874C8("Aniso", &m224, 0, 3, 1, 0, 0);
    g4->fn_80087994("Edge Filter", &m228, 0, 0);
    g4->fn_8008771C("Mip Bias", &m22C, -10.0f, 10.0f, 0.01f, 0, 0);
    atn::MindowsFolder* g5 = m04C->fn_8008937C("LOD");
    g5->fn_8008771C("Distance 1", &m20C[0], -1000.0f, 1000.0f, 0.5f, 0, 0);
    g5->fn_8008771C("Distance 2", &m20C[1], -1000.0f, 1000.0f, 0.5f, 0, 0);
    g5->fn_8008771C("Distance 3", &m20C[2], -1000.0f, 1000.0f, 0.5f, 0, 0);
    g5->fn_8008771C("No Motion", &m20C[3], -1000.0f, 1000.0f, 0.5f, 0, 0);
    g5->fn_8008771C("Half Motion", &m20C[4], -1000.0f, 1000.0f, 0.5f, 0, 0);
    g5->fn_800874C8("Half Rate", &m220, 1, 1000, 1, 0, 0);
    g5->fn_8008771C("Shader Dist", &m1B0, -1000.0f, 1000.0f, 0.5f, 0, 0);
    g5->fn_800874C8("Shader Bias", &m1B4, -10, 10, 1, 0, 0);
    g5->fn_8008771C("Node Area", &m1B8, 0.0f, 10000.0f, 1.0f, 0, 0);
    g5->fn_80087994("Node Debug", &m1BC, 0, 0);
    atn::MindowsFolder* g6 = m04C->fn_8008937C("Occlusion");
    g6->fn_80087994("Enabled", &m1D0, 0, 0);
    g6->fn_80087994("Enabled AABB", &m1D4, 0, 0);
    g6->fn_8008771C("ZBias", &m1D8, -1000.0f, 1000.0f, 0.01f, 0, 0);
    g6->fn_80087994("Debug Enabled", &m1DC, 0, 0);
    g6->fn_80087994("Debug Enabled 3D", &m1E4, 0, 0);
    g6->fn_80087994("Debug Model", &m1E0, 0, 0);
    g6->fn_80087E9C("Scale", &m1F8, 0.0f, 10.0f, 0.001f, 0, 0);
    g6->fn_8008771C("Model Area", &m1F4, 0.0f, 10000.0f, 5.0f, 0, 0);
    g6->fn_8008771C("Cull Dist", &m1EC, 0.0f, 10000.0f, 5.0f, 0, 0);
    g6->fn_8008771C("Cull Area", &m1F0, 0.0f, 10000.0f, 5.0f, 0, 0);
    atn::MindowsFolder* g7 = g3->fn_8008937C("ColorMatrix");
    m324.fn_800BC194(g7);
    GammaMenu_unk(&m3DC, g3->fn_8008937C("Gamma"));
    atn::MindowsFolder* g9 = g3->fn_8008937C("GodRay");
    m264.fn_800BB4FC(g9);
    atn::MindowsFolder* g10 = g3->fn_8008937C("Bloom");
    g10->fn_80087994("*Bloom Enabled", &m054.mEnabled, 0, 0);
    g10->fn_80087994("Bloom Debug", &m054.mDebug, 0, 0);
    g10->fn_80088AF4("*Color 1", &m054.mColor[0], 0.0f, 1.0f, 0.01f, 0, 0);
    g10->fn_80088AF4("*Color 2", &m054.mColor[1], 0.0f, 1.0f, 0.01f, 0, 0);
    g10->fn_80088AF4("*Color 3", &m054.mColor[2], 0.0f, 1.0f, 0.01f, 0, 0);
    g10->fn_800874C8("*Bias 1", &m054.mBias[0], 0, 2, 1, 0, 0);
    g10->fn_800874C8("*Bias 2", &m054.mBias[1], 0, 2, 1, 0, 0);
    g10->fn_800874C8("*Bias 3", &m054.mBias[2], 0, 2, 1, 0, 0);
    g10->fn_800874C8("*Scale 1", &m054.mScale[0], 0, 3, 1, 0, 0);
    g10->fn_800874C8("*Scale 2", &m054.mScale[1], 0, 3, 1, 0, 0);
    g10->fn_800874C8("*Scale 3", &m054.mScale[2], 0, 3, 1, 0, 0);
    g10->fn_8008771C("*Blur Width", &m054.mBlurWidth, 0.0f, 10.0f, 0.1f, 0, 0);
    g10->fn_8008771C("*Blur Height", &m054.mBlurHeight, 0.0f, 10.0f, 0.1f, 0, 0);
    g10->fn_800874C8("BloomSize", &m054.mSize, 1, 8, 1, 0, 0);
    g10->fn_800874C8("Strength", &m054.mStrength, 0, 128, 1, 0, 0);
    g10->fn_8008771C("Strength Scale", &m054.mStrengthScale, 0.0f, 1.0f, 0.02f, 0, 0);
    g10->fn_800874C8("Dark Steps", &m054.mDarkSteps, 0, 64, 1, 0, 0);
    g10->fn_80087858("Blur Angle", &m054.mBlurAngle, -180.0f, 180.0f, 2.0f, 0, 0);
    g10->fn_8008771C("Kernel0", &m054.mKernel[0], 0.0f, 100.0f, 0.1f, 0, 0);
    g10->fn_8008771C("Kernel1", &m054.mKernel[1], 0.0f, 100.0f, 0.1f, 0, 0);
    g10->fn_8008771C("Kernel2", &m054.mKernel[2], 0.0f, 100.0f, 0.1f, 0, 0);
    g10->fn_8008771C("Kernel3", &m054.mKernel[3], 0.0f, 100.0f, 0.1f, 0, 0);
    g10->fn_8008771C("Kernel4", &m054.mKernel[4], 0.0f, 100.0f, 0.1f, 0, 0);
    atn::MindowsFolder* g11 = g3->fn_8008937C("DoF");
    g11->fn_80087994("*Dof Enabled", &mDof.mEnabled, 0, 0);
    g11->fn_80087994("Dof Debug", &mDof.mDebug, 0, 0);
    g11->fn_80087994("Dof View", &mDof.mView, 0, 0);
    g11->fn_80087994("Clear Far", &mDof.mClearFar, 0, 0);
    g11->fn_8008771C("*Dof Start", &mDof.mStart, 0.0f, 100000.0f, 1.0f, 0, 0);
    g11->fn_8008771C("*Dof End", &mDof.mEnd, 0.0f, 100000.0f, 1.0f, 0, 0);
    g11->fn_8008771C("*Dof Near Start", &mDof.mNearStart, 0.0f, 100000.0f, 1.0f, 0, 0);
    g11->fn_8008771C("*Dof Near End", &mDof.mNearEnd, 0.0f, 100000.0f, 1.0f, 0, 0);
    g11->fn_800874C8("*Width", &mDof.mWidth, 16, 320, 16, 0, 0);
    g11->fn_800874C8("*Height", &mDof.mHeight, 16, lbl_8087EEE0->mHeight / 2, 16, 0, 0);
    g11->fn_8008771C("Blur Width", &mDof.mBlurWidth, 0.0f, 10.0f, 0.1f, 0, 0);
    g11->fn_8008771C("Blur Height", &mDof.mBlurHeight, 0.0f, 10.0f, 0.1f, 0, 0);
    atn::MindowsFolder* g12 = g3->fn_8008937C("MotionBlur");
    g12->fn_80087994("Enabled", &m240.mEnabled, 0, 0);
    g12->fn_80087994("Debug", &m240.mDebug, 0, 0);
    g12->fn_80087994("Frozen", &m240.mFrozen, 0, 0);
    g12->fn_8008771C("Scale", &m240.mScale, 0.0f, 100.0f, 0.1f, 0, 0);
    g12->fn_8008771C("Shift", &m240.mShift, 0.0f, 100.0f, 0.1f, 0, 0);
    g12->fn_80087994("StartBlend", &m240.mStartBlend, 0, 0);
    g12->fn_80087994("EndBlend", &m240.mEndBlend, 0, 0);
    g12->fn_8008771C("StartBlendSpeed", &m240.mStartBlendSpeed, 0.0f, 100.0f, 0.01f, 0, 0);
    g12->fn_8008771C("EndBlendSpeed", &m240.mEndBlendSpeed, 0.0f, 100.0f, 0.01f, 0, 0);
    atn::MindowsFolder* g13 = g3->fn_8008937C("Damage");
    g13->fn_80087994("Enabled", &m374.mEnabled, 0, 0);
    g13->fn_80087994("Debug", &m374.mDebug, 0, 0);
    g13->fn_80087858("Angle", &m374.mAngle, -360.0f, 360.0f, 0.05f, 0, 0);
    g13->fn_8008771C("Scale", &m374.mScale, -180.0f, 180.0f, 0.05f, 0, 0);
    g13->fn_8008771C("Zoom", &m374.mZoom, -0.9999999f, 100.0f, 0.05f, 0, 0);
    g13->fn_80088AF4("Color", &m374.mColor, 0.0f, 4.0f, 0.01f, 0, 0);
    atn::MindowsFolder* g14 = g3->fn_8008937C("Rain");
    m2AC.fn_800BB8D8(g14);
    atn::MindowsFolder* g15 = g3->fn_8008937C("Haze");
    m2BC.fn_800BBA64(g15);
    atn::MindowsFolder* g16 = m04C->fn_8008937C("Shadow");
    g16->fn_80087994("Shadow LOD", &m410, 0, 0);
    m104.fn_800BBEFC(g16);
    g16->fn_80087994("Shadow Debug", &m12C, 0, 0);
    g16->fn_80087994("No Depth", &m134, 0, 0);
    g16->fn_80087994("Force depth", &m184, 0, 0);
    g16->fn_80087994("Force project", &m188, 0, 0);
    g16->fn_80087994("Simple project", &m18C, 0, 0);
    g16->fn_8008771C("AABB bias", &m190, 0.0f, 10000.0f, 0.01f, 0, 0);
    g16->fn_80087994("Shadow Clamp", &m17C, 0, 0);
    g16->fn_8008771C("Clamp", &m180, 1.0f, 1000.0f, 1.0f, 0, 0);
    g16->fn_800874C8("Lod Bias", &m178, 0, 5, 1, 0, 0);
    g16->fn_80087994("Caster AABB", &m138, 0, 0);
    g16->fn_80087994("Generate Frustum", &m140, 0, 0);
    g16->fn_80087994("Enable Coverage", &m144, 0, 0);
    g16->fn_80087994("Debug Coverage", &m14C, 0, 0);
    g16->fn_80087994("Force Coverage", &m148, 0, 0);
    g16->fn_80087994("Cull shadow shaders", &m150, 0, 0);
    g16->fn_800874C8("Map Width", &m158, 16, 640, 16, 0, 0);
    g16->fn_800874C8("Map Height", &m15C, 16, 528, 16, 0, 0);
    g16->fn_8008771C("Min X", &m174, -5000.0f, 5000.0f, 10.0f, 0, 0);
    g16->fn_8008771C("Max X", &m170, -5000.0f, 5000.0f, 10.0f, 0, 0);
    g16->fn_8008771C("Min Y", &m16C, -5000.0f, 5000.0f, 10.0f, 0, 0);
    g16->fn_8008771C("Max Y", &m168, -5000.0f, 5000.0f, 10.0f, 0, 0);
    g16->fn_8008771C("Min Z", &m164, -5000.0f, 5000.0f, 10.0f, 0, 0);
    g16->fn_8008771C("Max Z", &m160, -5000.0f, 5000.0f, 10.0f, 0, 0);
    g16->fn_80087994("Use Depth Map", &m130, 0, 0);
    g16->fn_80087994("Self Shadow", &m13C, 0, 0);
    g16->fn_800874C8("Bias", &m154, -30000, 30000, 8, 0, 0);
    atn::MindowsFolder* g17 = m04C->fn_8008937C("Weather");
    g17->fn_80087994("Clouds Enabled", &m2F8, 0, 0);
    g17->fn_8008771C("Cloud Size", &m2FC, 1.0f, 100000.0f, 1.0f, 0, 0);
    g17->fn_8008771C("Cloud Speed X", &m300, -10000.0f, 10000.0f, 1.0f, 0, 0);
    g17->fn_8008771C("Cloud Speed Y", &m304, -10000.0f, 10000.0f, 1.0f, 0, 0);
    m04C->fn_80088FAC("ClearColor", &m03C, 0.0f, 1.0f, 0.01f, 0, 0);
    atn::MindowsFolder* g18 = m04C->fn_8008937C("2DBlur");
    g18->fn_8008771C("Blur Width", &m418, 0.0f, 10.0f, 0.1f, 0, 0);
    g18->fn_8008771C("Blur Height", &m41C, 0.0f, 10.0f, 0.1f, 0, 0);
    g18->fn_80087858("Blur Angle", &m420, -180.0f, 180.0f, 2.0f, 0, 0);
}

void GodRayParam_unk::fn_800BB4FC(atn::MindowsFolder* menu) {
    menu->fn_80087994("*Enabled", &mEnabled, 0, 0);
    menu->fn_80087994("Debug", &mDebug, 0, 0);
    menu->fn_800874C8("*Mode", &mMode, 0, 2, 1, 0, 0);
    menu->fn_80087994("*Directional", &mDirectional, 0, 0);
    menu->fn_80087E9C("*Position", &mPos, -10000.0f, 10000.0f, 0.01f, 0, 0);
    menu->fn_80088AF4("*Color", &mColor, 0.0f, 1.0f, 0.01f, 0, 0);
    menu->fn_8008771C("*BlurWidth", &mBlurWidth, -100.0f, 100.0f, 0.01f, 0, 0);
    menu->fn_8008771C("*BlurHeight", &mBlurHeight, -100.0f, 100.0f, 0.01f, 0, 0);
    menu->fn_80087994("Use Color", &mUseColor, 0, 0);
    menu->fn_8008771C("Radius", &mRadius, 0.0f, 1000.0f, 0.01f, 0, 0);
    menu->fn_8008771C("RadialScale", &mRadialScale, -100.0f, 100.0f, 0.01f, 0, 0);
    menu->fn_800874C8("Iterations", &mIterations, 0, 64, 1, 0, 0);
}

void GodRayParam_unk::fn_800BB6C0(RsCsv_unk* csv) {
    mEnabled = strcmp(csv->fn_8005B9CC(), "ON") == 0;
    if (mEnabled) {
        const char* tok = csv->fn_8005B9CC();
        do {
            if (strcmp("COLOR", tok) == 0) {
                mColor.r = fn_800DC288(csv->fn_8005B9CC());
                mColor.g = fn_800DC288(csv->fn_8005B9CC());
                mColor.b = fn_800DC288(csv->fn_8005B9CC());
            } else if (strcmp("POS", tok) == 0) {
                mDirectional = 0;
                mPos.x = fn_800DC288(csv->fn_8005B9CC());
                mPos.y = fn_800DC288(csv->fn_8005B9CC());
                mPos.z = fn_800DC288(csv->fn_8005B9CC());
            } else if (strcmp("DIR", tok) == 0) {
                mDirectional = 1;
                mPos.x = fn_800DC288(csv->fn_8005B9CC());
                mPos.y = fn_800DC288(csv->fn_8005B9CC());
                mPos.z = fn_800DC288(csv->fn_8005B9CC());
            } else if (strcmp("SIZE", tok) == 0) {
                mBlurWidth = fn_800DC288(csv->fn_8005B9CC());
                mBlurHeight = fn_800DC288(csv->fn_8005B9CC());
            } else if (strcmp("MODE", tok) == 0) {
                tok = csv->fn_8005B9CC();
                if (strcmp("POINT", tok) == 0) {
                    mMode = 0;
                } else if (strcmp("DIRECTION", tok) == 0) {
                    mMode = 1;
                } else if (strcmp("CAMERA", tok) == 0) {
                    mMode = 2;
                }
            } else {
                tok = csv->fn_8005B9CC();
            }
        } while (strcmp("", tok) != 0);
    }
}

void RainParam_unk::fn_800BB8D8(atn::MindowsFolder* menu) {
    menu->fn_80087994("Enabled", &mEnabled, 0, 0);
    menu->fn_80087994("Debug", &mDebug, 0, 0);
    menu->fn_8008771C("Rate", &mRate, 0.0f, 10.0f, 0.01f, 0, 0);
    menu->fn_8008771C("Warp", &mWarp, -100.0f, 100.0f, 0.01f, 0, 0);
}

void RainParam_unk::fn_800BB994(RsCsv_unk* csv) {
    mEnabled = strcmp(csv->fn_8005B9CC(), "ON") == 0;
    if (mEnabled) {
        const char* tok = csv->fn_8005B9CC();
        do {
            if (strcmp("WARP", tok) == 0) {
                mWarp = fn_800DC288(csv->fn_8005B9CC());
            } else if (strcmp("RATE", tok) == 0) {
                mRate = fn_800DC288(csv->fn_8005B9CC());
            } else {
                tok = csv->fn_8005B9CC();
            }
        } while (strcmp("", tok) != 0);
    }
}

void HazeParam_unk::fn_800BBA64(atn::MindowsFolder* menu) {
    menu->fn_80087994("Enabled", &mEnabled, 0, 0);
    menu->fn_80087994("Debug", &mDebug, 0, 0);
    menu->fn_8008771C("Warp", &mWarp, -100.0f, 100.0f, 0.01f, 0, 0);
    menu->fn_80087BB4("Scale", &mScale, 0.0f, 100.0f, 0.01f, 0, 0);
    menu->fn_80087BB4("Scroll", &mScroll, 0.0f, 100.0f, 0.001f, 0, 0);
    menu->fn_80087BB4("Position", &mPos, 0.0f, 640.0f, 0.001f, 0, 0);
    menu->fn_80087BB4("Size", &mSize, 1.0f, 640.0f, 0.001f, 0, 0);
    menu->fn_8008826C("Fade", &mFade, 0.0f, 1.0f, 0.001f, 0, 0);
}

void HazeParam_unk::fn_800BBBB0(RsCsv_unk* csv) {
    mEnabled = strcmp(csv->fn_8005B9CC(), "ON") == 0;
    if (mEnabled) {
        const char* tok = csv->fn_8005B9CC();
        do {
            if (strcmp("WARP", tok) == 0) {
                mWarp = fn_800DC288(csv->fn_8005B9CC());
            } else if (strcmp("SCALE", tok) == 0) {
                mScale.x = fn_800DC288(csv->fn_8005B9CC());
                mScale.y = fn_800DC288(csv->fn_8005B9CC());
            } else if (strcmp("SCROLL", tok) == 0) {
                mScroll.x = fn_800DC288(csv->fn_8005B9CC());
                mScroll.y = fn_800DC288(csv->fn_8005B9CC());
            } else if (strcmp("POS", tok) == 0) {
                mPos.x = fn_800DC288(csv->fn_8005B9CC());
                mPos.y = fn_800DC288(csv->fn_8005B9CC());
            } else if (strcmp("SIZE", tok) == 0) {
                mSize.x = fn_800DC288(csv->fn_8005B9CC());
                mSize.y = fn_800DC288(csv->fn_8005B9CC());
            } else if (strcmp("FADE", tok) == 0) {
                mFade.x = fn_800DC288(csv->fn_8005B9CC());
                mFade.y = fn_800DC288(csv->fn_8005B9CC());
                mFade.z = fn_800DC288(csv->fn_8005B9CC());
                mFade.w = fn_800DC288(csv->fn_8005B9CC());
            } else {
                tok = csv->fn_8005B9CC();
            }
        } while (strcmp("", tok) != 0);
    }
}

void ShadowParam_unk::fn_800BBD90(RsCsv_unk* csv) {
    if (strcmp(csv->fn_8005B9CC(), "ON") == 0) {
        mEnabled = 1;
        mCullDist = fn_800DC288(csv->fn_8005B9CC());
        float r = fn_800DC288(csv->fn_8005B9CC());
        float g = fn_800DC288(csv->fn_8005B9CC());
        float b = fn_800DC288(csv->fn_8005B9CC());
        mColor = RsColor_unk(r, g, b, 1.0f);
        float x = fn_800DC288(csv->fn_8005B9CC());
        float y = fn_800DC288(csv->fn_8005B9CC());
        float z = fn_800DC288(csv->fn_8005B9CC());
        mDir = atn::Vector3(x, y, z);
        if (strcmp(csv->fn_8005B9CC(), "ADD") == 0) {
            mMode = 1;
        }
    } else {
        mEnabled = 0;
    }
}

void ShadowParam_unk::fn_800BBEFC(atn::MindowsFolder* menu) {
    menu->fn_80087994("Shadow Enabled", &mEnabled, 0, 0);
    menu->fn_80087E9C("Direction", &mDir, -1.0f, 1.0f, 0.01f, 0, 0);
    menu->fn_8008771C("Cull Distance", &mCullDist, 0.0f, 5000.0f, 10.0f, 0, 0);
    menu->fn_80088AF4("Color", &mColor, 0.0f, 1.0f, 0.01f, 0, 0);
    menu->fn_800874C8("Mode", &mMode, 0, 1, 1, 0, 0);
}

void ColorMatrixParam_unk::fn_800BBFE8(RsCsv_unk* csv) {
    mEnabled = strcmp(csv->fn_8005B9CC(), "ON") == 0;
    mRows[0].x = fn_800DC288(csv->fn_8005B9CC());
    mRows[0].y = fn_800DC288(csv->fn_8005B9CC());
    mRows[0].z = fn_800DC288(csv->fn_8005B9CC());
    mRows[0].w = fn_800DC288(csv->fn_8005B9CC());
    mRows[1].x = fn_800DC288(csv->fn_8005B9CC());
    mRows[1].y = fn_800DC288(csv->fn_8005B9CC());
    mRows[1].z = fn_800DC288(csv->fn_8005B9CC());
    mRows[1].w = fn_800DC288(csv->fn_8005B9CC());
    mRows[2].x = fn_800DC288(csv->fn_8005B9CC());
    mRows[2].y = fn_800DC288(csv->fn_8005B9CC());
    mRows[2].z = fn_800DC288(csv->fn_8005B9CC());
    mRows[2].w = fn_800DC288(csv->fn_8005B9CC());
    mRows[3].x = fn_800DC288(csv->fn_8005B9CC());
    mRows[3].y = fn_800DC288(csv->fn_8005B9CC());
    mRows[3].z = fn_800DC288(csv->fn_8005B9CC());
    mRows[3].w = fn_800DC288(csv->fn_8005B9CC());
    mMono = strcmp(csv->fn_8005B9CC(), "ON") == 0;
    if (mMono) {
        mEnabled = 1;
    }
    mMonoRate = fn_800DC288(csv->fn_8005B9CC());
    fn_800DC12C(csv->fn_8005B9CC());
    mPriority = 0;
}

void ColorMatrixParam_unk::fn_800BC194(atn::MindowsFolder* menu) {
    menu->fn_80087994("Enabled", &mEnabled, 0, 0);
    menu->fn_800874C8("Priority", &mPriority, -10, 10, 1, 0, 0);
    menu->fn_8008826C("Row 0", &mRows[0], 0.0f, 4.0f, 0.01f, 0, 0);
    menu->fn_8008826C("Row 1", &mRows[1], 0.0f, 4.0f, 0.01f, 0, 0);
    menu->fn_8008826C("Row 2", &mRows[2], 0.0f, 4.0f, 0.01f, 0, 0);
    menu->fn_8008826C("Row 3", &mRows[3], -0.5f, 0.5f, 0.01f, 0, 0);
    menu->fn_80087994("MonoEnable", &mMono, 0, 0);
    menu->fn_8008771C("MonoRate", &mMonoRate, 0.0f, 4.0f, 0.01f, 0, 0);
}

GammaParams_unk::GammaParams_unk() : mDebug(0), mEnable(0), mDepth(0.0f), mIndX(0.08f), mIndY(1.0f) {
    for (int i = 0; i < 8; i++) {
        mGamma[i] = 1.0f;
    }
}

void GammaParams_unk::fn_800BC328(RsCsv_unk* csv) {
    mEnable = strcmp(csv->fn_8005B9CC(), "ON") == 0;
    if (mEnable) {
        const char* tok = csv->fn_8005B9CC();
        do {
            if (strcmp("LUT", tok) == 0) {
                mIndX = fn_800DC288(csv->fn_8005B9CC());
            } else if (strcmp("PRIORITY", tok) == 0) {
                mDepth = fn_800DC288(csv->fn_8005B9CC());
            } else if (strcmp("GAMMA", tok) == 0) {
                for (int i = 0; i < 8; i++) {
                    mGamma[i] = fn_800DC288(csv->fn_8005B9CC());
                }
            } else {
                tok = csv->fn_8005B9CC();
            }
        } while (strcmp("", tok) != 0);
    }
}

// inferred: draw sort key of a model (called by atn/ModelDraw_unk): 6 low bits of m04, bits 4-26
// of the address of the material m08 and its sort mode (m08->m44) in the top 4 bits; names invented
#include "atn/Material_unk.h"
struct RsSortKey_unk {
    unsigned int mKey;
    unsigned int m04;
    Material_unk* m08;
};
extern "C" void fn_800BC438(RsSortKey_unk* k) {
    k->mKey = ((((unsigned int)k->m08 >> 4) & 0x7FFFFF) << 6) | (k->m04 & 0x3F);
    if (k->m08 != 0) {
        k->mKey |= k->m08->m44 << 28;
    }
}
