#ifndef ATN_SHADER_UNK_H
#define ATN_SHADER_UNK_H

namespace atn {
class MindowsFolder;
}

// Shaders of the models (src/atn/Shader_unk.cpp) and their manager (src/atn/ShaderManager_unk.cpp).
// All names are invented.
#include "atn/Array_unk.h"
#include "atn/GXDecl.h"
#include "std/vector.h"

extern "C" unsigned int fn_800DC6B4(const char* s); // inferred: string hash

namespace atn {
class LH_Model;
}

namespace atn {

// inferred: texture coordinate generation of a material (0x1C bytes; GXSetTexCoordGen2 arguments)
struct ShaderTexGen_unk {
    int m00[4];
    int mFunc; // 0x10
    int mSrc;  // 0x14
    int mMtx;  // 0x18
};

// inferred: texture matrix of a texture coordinate (0x30 bytes); mType: 0 plain, 1-4 matrix types
struct ShaderTexMtx_unk {
    int m00[4];
    int mType; // 0x10
    int m14[2];
    float mScaleU; // 0x1C: UV transform of the texture stage (atn/MaterialParser_unk)
    float mScaleV;
    float mRot;
    float mTransU;
    float mTransV;
};

// inferred: sampler of a texture of a material (wrap and filter modes of the texture stage)
struct ShaderTexInfo_unk {
    int m00[7];
    int mWrapS;     // 0x1C
    int mWrapT;     // 0x20
    int m24;
    int mMinFilter; // 0x28
    int mMagFilter; // 0x2C
};

// inferred: indirect stage (GXSetIndTexOrder / GXSetIndTexCoordScale)
struct ShaderIndStage_unk {
    int mTexMap;   // 0x00
    int mTexCoord; // 0x04: index of the material texture coordinate
    int mScaleS;   // 0x08
    int mScaleT;   // 0x0C
};

// inferred: TEV stage of a material (0x88 bytes; arguments of the GXSetTev* calls)
struct ShaderTevStage_unk {
    int mChannel;      // 0x00: 0 none, 1-3 color channel
    int mTexMap;       // 0x04
    int mTexCoord;     // 0x08
    int mRasSwap;      // 0x0C
    int mTexSwap;      // 0x10
    int mColorIn[4];   // 0x14
    int mKColorSel;    // 0x24
    int mColorOp;      // 0x28
    int mColorBias;    // 0x2C
    int mColorScale;   // 0x30
    int mColorClamp;   // 0x34
    int mColorReg;     // 0x38
    int mAlphaIn[4];   // 0x3C
    int mKAlphaSel;    // 0x4C
    int mAlphaOp;      // 0x50
    int mAlphaBias;    // 0x54
    int mAlphaScale;   // 0x58
    int mAlphaClamp;   // 0x5C
    int mAlphaReg;     // 0x60
    int mIndStage;     // 0x64
    int mIndFormat;    // 0x68
    int mIndBias;      // 0x6C
    int mIndMtx;       // 0x70
    int mIndWrapS;     // 0x74
    int mIndWrapT;     // 0x78
    int mIndAddPrev;   // 0x7C
    int mIndUtcLod;    // 0x80
    int mIndAlphaSel;  // 0x84
};

// inferred: array of a model file {count, data}. Not atn::SimpleArray: the description is a plain structure (the
// constructor of ShaderTex_unk reads it before storing its own members, 0x800C4338)
template <class T>
struct ShaderArray_unk {
    unsigned int size() const { return mSize; }
    T& operator[](int i) const { return mData[i]; }
    int mSize;
    T* mData;
};

// inferred: color channel (0x18 bytes; arguments of GXSetChanCtrl)
struct ShaderChan_unk {
    int mId;     // 0x00
    int mEnable; // 0x04
    int mAmbSrc; // 0x08
    int mMatSrc; // 0x0C
    int mDiffFn; // 0x10
    int mAttnFn; // 0x14
};

// inferred: material description of a model file (layout from the readers below, names invented)
struct ShaderDesc_unk {
    unsigned char m000[0x10];
    const char* m010; // inferred: shader name
    GXColor m014;
    GXColor m018;
    GXColor m01C;
    GXColor m020;
    int m024[12];
    GXColor m054;
    unsigned char m058[0x60 - 0x58];
    GXColor mKColor3; // 0x060: GXSetTevKColor(GX_KCOLOR3)
    int m064;
    unsigned char m068[0x74 - 0x68];
    int m074;
    unsigned char m078[4];
    int m07C;
    int mChanCount;                  // 0x080: color and alpha channels
    ShaderChan_unk mChans[4];        // 0x084
    ShaderArray_unk<ShaderTexInfo_unk*> mTexInfos; // 0x0E4: texture stages
    ShaderArray_unk<ShaderTexGen_unk*> mTexGens;   // 0x0EC: texture coordinates
    ShaderArray_unk<ShaderTexMtx_unk*> mTexMtxs;   // 0x0F4
    int mIndMtxCount;                // 0x0FC
    float mIndUv[3][5];              // 0x100: UV transform of the indirect stages
    int mIndStageCount;              // 0x13C
    ShaderIndStage_unk mIndStages[4]; // 0x140
    unsigned char mSwapTables[3][4]; // 0x180: GXSetTevSwapModeTable 0-2
    unsigned char m18C[4];
    int mTevStageCount;              // 0x190
    ShaderTevStage_unk mTevStages[16]; // 0x194
    int mA14;
    int mA18;
    unsigned char mA1C[0xA28 - 0xA1C];
    int mA28;
    int mA2C;
    int mA30;
    unsigned char mA34[4];
    int mA38;
    int mA3C;
    int mA40;
    unsigned char mA44[4];
    ShaderArray_unk<const char*> mTexNames; // 0xA48
};

} // namespace atn

// inferred: one texture of a shader (12 bytes); the shader sorts them by id. The fields are in a
// POD base: copies of the entries go through the stack, as in the original
struct ShaderTexEntryData_unk {
    int mId;
    int mIndex;
    struct TexStage_unk* mBind;
};

struct ShaderTexEntry_unk : ShaderTexEntryData_unk {
    ShaderTexEntry_unk() {
        mId = -1;
        mIndex = -1;
        mBind = 0;
    }
    ShaderTexEntry_unk(int id, int index) {
        mId = id;
        mIndex = index;
        mBind = 0;
    }
    bool operator<(const ShaderTexEntry_unk& o) const {
        if (mId < o.mId) {
            return true;
        }
        return false;
    }
};

// inferred: a shader (0x14 bytes)
struct ShaderTex_unk {
    ShaderTex_unk(void* model, const atn::ShaderDesc_unk* desc);
    ~ShaderTex_unk();

    atn::SimpleArray<ShaderTexEntry_unk> mTextures; // inferred: sorted by id
    atn::SimpleArray<int> mOrder;                   // inferred: index of each texture in mTextures
    atn::ShaderDesc_unk* mDesc;
};

// inferred: one level of detail of a material: a shader and the distance where it starts
struct ShaderLODEntry_unk {
    ShaderLODEntry_unk(); // inferred: written (the copy goes member by member, 0x800C507C); defined in atn/Shader_unk.cpp
    ShaderTex_unk* mShader;
    float mDistance;
};

// inferred: shaders of a material sorted by distance (0x10 bytes)
struct ShaderLOD_unk {
    ShaderLOD_unk();
    ~ShaderLOD_unk();
    void fn_800C4ECC(ShaderTex_unk* shader, float distance);
    void fn_800C4F38(struct Material_unk** out) const;
    void fn_800C4F70(atn::MindowsFolder* parent);

    int m00; // inferred: reference count (debug menu "RefCount")
    std::vector<ShaderLODEntry_unk> mLODs;
};

// inferred: owner of all the shaders (0x24 bytes, lbl_8087EFE0)
struct ShaderManager_unk {
    ShaderManager_unk();
    void LoadShaders_unk(unsigned int, unsigned int); // inferred: first and end index of the shader files
    void CreateLODs_unk();
    ShaderLOD_unk* fn_800C5F5C(const char* name); // inferred: LOD list of a shader by name
    ShaderLOD_unk* fn_800C5FF0(unsigned int hash) const;
    struct Material_unk* fn_800C607C(int code);
    // inferred: shader by name (name invented)
    ShaderTex_unk* FindShader_unk(const char* name) {
        unsigned int hash = fn_800DC6B4(name);
        for (ShaderTex_unk** it = mShaders.begin(); it != mShaders.end(); it++) {
            if (hash == fn_800DC6B4((*it)->mDesc->m010)) {
                return *it;
            }
        }
        return 0;
    }

    std::vector<ShaderTex_unk*> mShaders;
    std::vector<atn::LH_Model*> mModels; // inferred: the shader files
    std::vector<ShaderLOD_unk*> mLODs;
};

extern "C" int fn_8007B078(const char* name);   // inferred: id of a texture name, -1 if unknown
extern "C" const char* fn_80081C34(int id);     // inferred: path of the default texture of an id
extern "C" int fn_800D1C60(int mode);           // inferred: mapping tables (atn/Task.cpp)
extern "C" int fn_800D1CD4(unsigned int mode);
extern "C" ShaderManager_unk* lbl_8087EFE0;

#endif
