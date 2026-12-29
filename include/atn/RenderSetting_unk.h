#ifndef ATN_RENDERSETTING_UNK_H
#define ATN_RENDERSETTING_UNK_H

namespace atn {
class MindowsFolder;
}

#include "math/Vec.h"
#include "atn/Csv.h"
#include "atn/ColorMatrixParam_unk.h"

// inferred: render settings edited from the debug menu (lbl_8087EFA8, created by fn_800B95C4).
// Class and member names are invented; the comments give the debug menu labels.

// inferred: gamma post effect parameters (see atn/PostFxGamma.cpp)
struct GammaParams_unk {
    GammaParams_unk(); // 0x800BC2E0
    void fn_800BC328(RsCsv_unk* csv);

    int mDebug;      // 0x00
    int mEnable;     // 0x04
    float mDepth;    // 0x08: Priority
    float mGamma[8]; // 0x0C: Gamma %d
    float mIndX;     // 0x2C: LUT Scale
    float mIndY;     // 0x30: Gamma Scale
};

// codegen: weights of the blur (a member with its own constructor: the constructor of RenderConfig schedules the
// stores of the block as if it had one address less before them); name invented
struct BloomKernel_unk {
    BloomKernel_unk() {
        m[0] = 2.0f;
        m[1] = 1.0f;
        m[3] = 1.0f;
        m[2] = 0.5f;
        m[4] = 0.5f;
    }
    float m[5];
};

// inferred: bloom parameters (names of the "Bloom" menu; Event::ActionCameraEffect copies a whole one,
// 0x8055BCA8)
struct BloomParam_unk {
    BloomParam_unk()
        : mEnabled(1), mDebug(0), mSize(3), mDarkSteps(3), mStrength(1), mStrengthScale(1.0f), mBlurWidth(1.25f),
          mBlurHeight(1.25f), mBlurAngle(0.0f) {
        mColor[0] = RsColor_unk(1.0f, 1.0f, 1.0f, 1.0f);
        mColor[1] = RsColor_unk(1.0f, 1.0f, 1.0f, 1.0f);
        mColor[2] = RsColor_unk(1.0f, 1.0f, 1.0f, 1.0f);
        mBias[0] = 0;
        mBias[1] = 0;
        mBias[2] = 0;
        mScale[0] = 0;
        mScale[1] = 0;
        mScale[2] = 0;
    }

    int mEnabled;         // 0x00: *Bloom Enabled
    int mDebug;           // 0x04: Bloom Debug
    int mSize;            // 0x08: BloomSize
    int mDarkSteps;       // 0x0C: Dark Steps
    int mStrength;        // 0x10: Strength
    float mStrengthScale; // 0x14: Strength Scale
    float mBlurWidth;     // 0x18: *Blur Width
    float mBlurHeight;    // 0x1C: *Blur Height
    float mBlurAngle;     // 0x20: Blur Angle
    BloomKernel_unk mKernel; // 0x24: Kernel0-4
    RsColor_unk mColor[3]; // 0x38: *Color 1-3 (MapTask::CreateParts reads them in a loop with the bias and scale)
    int mBias[3];         // 0x68: *Bias 1-3
    int mScale[3];        // 0x74: *Scale 1-3
};


// inferred: damage post effect parameters (not DamageParam_unk of game/DamageCalc_unk.h)
struct DamageEffectParam_unk {
    DamageEffectParam_unk() : mEnabled(0), mDebug(0), mColor(1.0f, 1.0f, 1.0f, 1.0f), mAngle(0.0f), mScale(0.0f), mZoom(0.0f) {}
    int mEnabled;        // 0x00
    int mDebug;          // 0x04
    RsColor_unk mColor;  // 0x08: Color
    float mAngle;        // 0x18: Angle
    float mScale;        // 0x1C: Scale
    float mZoom;         // 0x20: Zoom
};

// codegen: depth of field parameters (names of the "Dof" menu; MapTask::fn_8049ED90 assigns a
// default one, which is built on the stack and copied)
struct DofParam_unk {
    DofParam_unk()
        : mEnabled(1), mDebug(0), mView(0), mClearFar(1), mStart(200.0f), mEnd(500.0f), mNearStart(30.0f),
          mNearEnd(10.0f), mWidth(320), mHeight(224), mBlurWidth(1.5f), mBlurHeight(1.5f) {}

    int mEnabled;      // 0x00: *Dof Enabled
    int mDebug;        // 0x04: Dof Debug
    int mView;         // 0x08: Dof View
    int mClearFar;     // 0x0C: Clear Far
    float mStart;      // 0x10: *Dof Start
    float mEnd;        // 0x14: *Dof End
    float mNearStart;  // 0x18: *Dof Near Start
    float mNearEnd;    // 0x1C: *Dof Near End
    int mWidth;        // 0x20: *Width
    int mHeight;       // 0x24: *Height
    float mBlurWidth;  // 0x28: Blur Width
    float mBlurHeight; // 0x2C: Blur Height
};

namespace atn {

// inferred: render settings of the game (real name from the weak copies
// SetClearColor__Q23atn12RenderConfigFRCQ23atn5Color and __as__Q33atn12RenderConfig6GodRay); lbl_8087EFA8
class RenderConfig {
public:
    // inferred: god ray parameters (also in the map parts, see game/MapPartsBase); real name from the weak copy
    // __as__Q33atn12RenderConfig6GodRay (0x8052BBEC, game/NewCampTask.cpp)
    struct GodRay {
        GodRay()
            : mEnabled(0), mDebug(0), m08(2), mIterations(3), mDirectional(1), mUseColor(0), mMode(0),
              mBlurWidth(-3.0f), mBlurHeight(-3.0f), mRadialScale(1.0f), mColor(0.75f, 0.75f, 0.75f, 1.0f),
              mPos(0.0f, 1.0f, 0.0f), mRadius(100.0f) {}
        void fn_800BB4FC(atn::MindowsFolder* menu);
        void fn_800BB6C0(RsCsv_unk* csv);

        int mEnabled;        // 0x00: *Enabled
        int mDebug;          // 0x04: Debug
        int m08;
        int mIterations;     // 0x0C: Iterations
        int mDirectional;    // 0x10: *Directional
        int mUseColor;       // 0x14: Use Color
        int mMode;           // 0x18: *Mode (POINT, DIRECTION, CAMERA)
        float mBlurWidth;    // 0x1C: *BlurWidth
        float mBlurHeight;   // 0x20: *BlurHeight
        float mRadialScale;  // 0x24: RadialScale
        RsColor_unk mColor;  // 0x28: *Color
        atn::Vector3 mPos;   // 0x38: *Position
        float mRadius;       // 0x44: Radius
    };

    void fn_8052D3D0(const MotionBlurParam_unk& blur) { m240 = blur; } // inferred: weak copy 0x8052D3D0
    MotionBlurParam_unk* fn_8052D3C8() { return &m240; } // inferred: weak copy 0x8052D3C8
    GammaParams_unk* fn_8052B7F0() { return &m3DC; } // inferred: weak copy 0x8052B7F0
    float fn_802F0988() { return m3A4; } // inferred: weak copy 0x802F0988
    RenderConfig();
    // inferred: weak copies of game/GameTask.cpp (0x80366D40-0x80366E08, 0x80373100); names invented except
    // SetColorMatrix (RSO)
    void SetColorMatrix(const ColorMatrixParam_unk& p) { m324 = p; }
    void SetClearColor(const RsColor_unk& color) { m03C = color; } // weak copy 0x804D0304 (atn/PacketPack.cpp)
    inline DamageEffectParam_unk* GetDamage_unk();         // atn/RenderReset_unk.h
    inline void SetDamage_unk(DamageEffectParam_unk p); // atn/RenderReset_unk.h (game/GameUI.cpp calls it)
    inline void SetMotionBlur_unk(int enabled);
    void SetFrameSpeed_unk(float speed) { m3A4 = speed; }
    ColorMatrixParam_unk* GetColorMatrix_unk() { return &m324; }
    // inferred: frame speed
    float GetFrameSpeed_unk() const { return m3A4; }
    // inferred: accessors of the post effect blocks, used like SetColorMatrix by ResetPostFx_unk (names invented)
    inline void SetBloom_unk(const BloomParam_unk& p); // atn/RenderReset_unk.h
    inline BloomParam_unk* GetBloom_unk(); // atn/RenderReset_unk.h
    DofParam_unk* GetDof_unk() { return &mDof; }
    void SetGodRay_unk(const GodRay& p) { m264 = p; }
    inline void ResetPostFx_unk(); // inferred: default post effects (atn/RenderReset_unk.h; name invented)
    // inferred: default shadow (inlined in MapTask::fn_8049ED90; name invented)
    void ResetShadow_unk() { m104 = ShadowParam_unk(); }

    atn::MindowsFolder* m000; // 0x000: inferred: "Render" menu
    int m004;                 // DrawLight
    int m008;                 // UnuseModelFrustum
    int m00C;                 // DrawModelBone
    int m010;                 // DrawModelBounding
    int m014;                 // ModelDrawOff
    int m018;                 // DrawSafeArea
    int m01C;                 // Draw4:3Area
    int m020;                 // Wireframe
    int m024;
    int m028;                 // Disable LightMap
    int m02C;                 // Disable Fog
    int m030;                 // Gamma (mode)
    int m034;                 // Gamma (value)
    int m038;                 // ScreenShot
    RsColor_unk m03C;         // ClearColor
    atn::MindowsFolder* m04C;               // inferred: root of the debug menu
    int m050;                 // Simple Shaders
    BloomParam_unk m054;      // Bloom
    DofParam_unk mDof;        // 0x0D4: Dof
    ShadowParam_unk m104;     // Shadow
    int m12C;                 // Shadow Debug
    int m130;                 // Use Depth Map
    int m134;                 // No Depth
    int m138;                 // Caster AABB
    int m13C;                 // Self Shadow
    int m140;                 // Generate Frustum
    int m144;                 // Enable Coverage
    int m148;                 // Force Coverage
    int m14C;                 // Debug Coverage
    int m150;                 // Cull shadow shaders
    int m154;                 // Bias
    int m158;                 // Map Width
    int m15C;                 // Map Height
    float m160;               // Max Z
    float m164;               // Min Z
    float m168;               // Max Y
    float m16C;               // Min Y
    float m170;               // Max X
    float m174;               // Min X
    int m178;                 // Lod Bias
    int m17C;                 // Shadow Clamp
    float m180;               // Clamp
    int m184;                 // Force depth
    int m188;                 // Force project
    int m18C;                 // Simple project
    float m190;               // AABB bias
    int m194;
    float m198;
    float m19C;
    float m1A0;
    float m1A4;
    float m1A8;
    float m1AC;
    float m1B0;               // Shader Dist
    int m1B4;                 // Shader Bias
    float m1B8;               // Node Area
    int m1BC;                 // Node Debug
    float m1C0;               // Camera Near
    float m1C4;               // Camera Far
    int m1C8;                 // Show GPU Info
    int m1CC;                 // GPU Info Depth
    int m1D0;                 // Occlusion: Enabled
    int m1D4;                 // Enabled AABB
    float m1D8;               // ZBias
    int m1DC;                 // Debug Enabled
    int m1E0;                 // Debug Model
    int m1E4;                 // Debug Enabled 3D
    int m1E8;
    float m1EC;               // Cull Dist
    float m1F0;               // Cull Area
    float m1F4;               // Model Area
    atn::Vector3 m1F8;        // Scale
    int m204;                 // Delta Shader
    int m208;                 // Force Lighting Off
    float m20C[5];            // LOD: Distance 1-3, No Motion, Half Motion
    int m220;                 // Half Rate
    int m224;                 // Aniso
    int m228;                 // Edge Filter
    float m22C;               // Mip Bias
    int m230;                 // Force No Mips
    int m234;                 // Show Mips
    float m238;
    float m23C;
    MotionBlurParam_unk m240; // MotionBlur
    GodRay m264;              // GodRay
    RainParam_unk m2AC;       // Rain
    HazeParam_unk m2BC;       // Haze
    int m2F8;                 // Clouds Enabled
    float m2FC;               // Cloud Size
    float m300;               // Cloud Speed X
    float m304;               // Cloud Speed Y
    int m308;                 // View Reflection
    int m30C;
    int m310;
    int m314;
    int m318;
    int m31C;                 // View Mask
    int m320;                 // View Mask Full
    ColorMatrixParam_unk m324; // ColorMatrix
    DamageEffectParam_unk m374;     // Damage
    int m398;                 // Deferred
    int m39C;                 // DeferredSort
    int m3A0;                 // Material Delta
    float m3A4;               // FrameSpeed
    int m3A8;                 // CacheMode
    int m3AC;                 // VFilter: Filter
    int m3B0[8];              // -3 .. 3, SUM
    int m3D0;
    int m3D4;
    float m3D8;
    GammaParams_unk m3DC;     // Gamma
    int m410;                 // Shadow LOD
    int m414;                 // Fps15
    float m418;               // 2DBlur: Blur Width
    float m41C;               // Blur Height
    float m420;               // Blur Angle
};

} // namespace atn

// inferred: the old name of atn::RenderConfig::GodRay (used by the units written before it was found)
typedef atn::RenderConfig::GodRay GodRayParam_unk;

extern "C" atn::RenderConfig* lbl_8087EFA8; // render settings (created by fn_800B95C4)

extern "C" void fn_800B95C4(); // inferred: creates the render settings

#endif
