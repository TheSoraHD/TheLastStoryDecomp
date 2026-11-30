#ifndef ATN_GRAPHICSDEVICE_H
#define ATN_GRAPHICSDEVICE_H

#include "math/Vec.h"
#include "atn/Camera_unk.h"
#include "atn/GXStateBits_unk.h"
#include "atn/Vec2_unk.h"

// SDK structures used by the graphics device (the SDK headers are not on the game include path;
// same layout and tags as revolution/gx and revolution/vi).
#include "sdk/gxstruct.h"
struct GXVtxDescList {
    int attr; // 0x00
    int type; // 0x04
};
struct GXVtxAttrFmtList {
    int attr;           // 0x00
    int cnt;            // 0x04
    int type;           // 0x08
    unsigned char frac; // 0x0C
};
struct GXFifoObj;

// texture projected on the models by the effect of flag bits 2 and 3 of fn_80074EC8 (fn_80073194): the
// light projected on the characters (atn/CharaLightData_unk.h)
struct CharaLightData_unk;

namespace atn {
struct Light;
}
typedef atn::Light Light_unk;

namespace atn {

class Texture;
typedef Texture Texture_unk;
class ITextureCacheManager;
struct ShaderDesc_unk;

// inferred: vertex format of a model (attribute formats, then descriptors; 26 entries + GX_VA_NULL),
// built by LoadModel (atn/LH_Model) and compared before loading it (fn_80071088)
struct VtxAttrFmtArray_unk {
    VtxAttrFmtArray_unk() {}
    VtxAttrFmtArray_unk(const VtxAttrFmtArray_unk& other) {
        for (int i = 0; i < 27; i++) {
            mList[i] = other.mList[i];
        }
    }
    GXVtxAttrFmtList mList[27];
};
struct VtxDescArray_unk {
    VtxDescArray_unk() {}
    VtxDescArray_unk(const VtxDescArray_unk& other) {
        for (int i = 0; i < 27; i++) {
            mList[i] = other.mList[i];
        }
    }
    GXVtxDescList mList[27];
};
struct VtxFormat_unk {
    VtxFormat_unk(const VtxDescArray_unk& desc, const VtxAttrFmtArray_unk& fmt); // 0x80070E14
    VtxFormat_unk(const VtxFormat_unk& other) {
        for (int i = 0; i < 27; i++) {
            mAttrFmt.mList[i] = other.mAttrFmt.mList[i];
        }
        for (int i = 0; i < 27; i++) {
            mDesc.mList[i] = other.mDesc.mList[i];
        }
    }

    VtxAttrFmtArray_unk mAttrFmt; // 0x000
    VtxDescArray_unk mDesc;       // 0x1B0
};


// inferred: one dirty bit per field of GXStateBits_unk (bits 0-11, in field order)
struct GXDirtyBits_unk {
    GXDirtyBits_unk() : mMask(0) {}
    unsigned int mMask : 12;
    unsigned int mLow : 20;
};


// inferred: shadow map passed to fn_80074EC8 for the effect of flag bit 5 (fn_80074B24): light
// camera and its depth texture. Names invented.
struct ShadowMap_unk {
    int mFlags;           // 0x00: bit 0: also the alpha
    Texture_unk* mTex;    // 0x04: null: sys_petrify.texture
    Camera_unk mCamera;   // 0x08
};

// inferred: graphics device / GX render state (lbl_8087EEE0, 0x8E8 bytes; atn_graphics_device.cpp).
// Name and fields from the functions of atn/GraphicsDevice.cpp (0x80070E14-0x8007708C) and its users
// (game/main.cpp, game/HomeButton_unk.cpp, atn/Layer3D.cpp). One type for every file: do not add
// another partial view of this object.
struct GraphicsDevice_unk {
    // inferred: weak copies in game/GameUI.cpp (0x803D71BC, 0x803D71CC); names invented
    int GetWidth_unk() const { return mWidth; }
    int GetHeight_unk() const { return mHeight; }
    int fn_800713D4(int, int);
    void fn_8007192C();
    void fn_80071AFC();
    void fn_80071D60(int);
    void fn_80071D68(const float[4][4]);
    void fn_80071D74(const float[4][4]);
    void fn_80071D80(atn::Texture_unk*);
    void fn_80071E04();
    void fn_80072914(int);
    void fn_80074EC8(const atn::ShaderDesc_unk*, int, CharaLightData_unk*, CharaLightData_unk*, atn::ShadowMap_unk*);
    void fn_80075DEC();
    void fn_80075F58(int, int, int, int);
    void fn_800760BC(unsigned int, unsigned int, unsigned int, unsigned int);
    void fn_800760D0();
    void fn_80076174(int);
    void fn_800761A8();
    void fn_800763C0(unsigned int, atn::Texture_unk*);
    void fn_800763FC(const void*, unsigned int);
    void fn_8007642C(int, Light_unk*);
    void fn_80076760(unsigned int, unsigned int);
    void fn_80076A28(const atn::GXStateBits_unk*);
    void fn_80076BE4(const VtxFormat_unk*);
    int fn_80076C44(const VtxFormat_unk&);
    void fn_80076F88(unsigned int);
    float fn_80076FF8() const;
    // inferred: vertex format shared by the models that use it (fn_80076C44, fn_80076F88)
    struct VtxFormatRef_unk {
        VtxFormatRef_unk() : mFormat(0), mRefs(0) {}
        VtxFormat_unk* mFormat; // 0x00
        int mRefs;              // 0x04
    };

    GraphicsDevice_unk(); // 0x80071274

    GXRenderModeObj mRMode;               // 0x00: adjusted for overscan (fn_800713D4)
    int mWidth;                           // 0x3C: EFB size used by the texture copy (fn_80071D80)
    int mHeight;                          // 0x40
    int mWide;                            // 0x44: SCGetAspectRatio (16:9)
    unsigned int mClearColor;             // 0x48: inferred: GXColor as a word
    unsigned int mClearZ;                 // 0x4C
    GXFifoObj* mFifo;                     // 0x50
    void* mFifoBuffer;                    // 0x54
    Vec2_unk mOffset;                     // 0x58: inferred: added to the viewport and scissor (saved by LayerPostFx)
    int mViewX;                           // 0x60: viewport/scissor rectangle (fn_800760D0)
    int mViewY;                           // 0x64
    int mViewW;                           // 0x68
    int mViewH;                           // 0x6C
    void* mXfb0;                          // 0x70
    void* mXfb1;                          // 0x74
    void* mCurrentXfb;                    // 0x78
    void* mNextXfb;                       // 0x7C
    const void* mTexObjs[8];              // 0x80: GXTexObj loaded in each map (fn_800763C0)
    Light_unk* mLights[8];                // 0xA0: light loaded in each GX light (fn_8007642C)
    const ShaderDesc_unk* mShaderDesc;   // 0xC0: material of the last fn_80074EC8
    int mShaderFlags;                     // 0xC4: its flags (effects that did not fit are cleared)
    ShadowMap_unk* mShadow;               // 0xC8: its shadow
    int mCC;                              // 0xCC (fn_80071D60)
    GXStateBits_unk mState;               // 0xD0: requested state
    GXStateBits_unk mAppliedState;        // 0xD4: state last sent to GX (fn_800761A8)
    GXDirtyBits_unk mDirty;               // 0xD8: fields of mState that differ from mAppliedState
    const VtxFormat_unk* mVtxFormat;      // 0xDC: current vertex format (fn_80076BE4)
    VtxFormatRef_unk mVtxFormats[256];    // 0xE0: cache of vertex formats (fn_80076C44)
    ITextureCacheManager* mTexCache;      // 0x8E0: texture cache of the region callback (fn_80076FD4)
    void* mPrevRegionCallback;            // 0x8E4
};

} // namespace atn

// The class name is not known (no RTTI), so the functions keep their C names (callers in other units
// declare them so).
extern "C" int fn_80071088(const atn::VtxFormat_unk* a, const atn::VtxFormat_unk* b);
extern "C" void fn_80071220();
extern "C" int fn_800713D4(atn::GraphicsDevice_unk* device, int width, int height);
extern "C" void fn_80071D60(atn::GraphicsDevice_unk* device, int value);
extern "C" void fn_80071D68(atn::GraphicsDevice_unk* device, const float projection[4][4]);
extern "C" void fn_80071D74(atn::GraphicsDevice_unk* device, const float projection[4][4]);
extern "C" void fn_80071D80(atn::GraphicsDevice_unk* device, atn::Texture_unk* texture);
extern "C" void fn_800760BC(atn::GraphicsDevice_unk* device, unsigned int left, unsigned int top,
                            unsigned int width, unsigned int height);
extern "C" void fn_800760D0(atn::GraphicsDevice_unk* device);
extern "C" void fn_80076174(atn::GraphicsDevice_unk* device, int enabled);
extern "C" void fn_800763C0(atn::GraphicsDevice_unk* device, unsigned int map, atn::Texture_unk* tex);
extern "C" void fn_800763FC(atn::GraphicsDevice_unk* device, const void* texObj, unsigned int map);
extern "C" void fn_8007642C(atn::GraphicsDevice_unk* device, int index, Light_unk* light);
extern "C" int fn_80076C44(atn::GraphicsDevice_unk* device, const atn::VtxFormat_unk& format);
extern "C" void fn_80076F88(atn::GraphicsDevice_unk* device, unsigned int index);

#endif
