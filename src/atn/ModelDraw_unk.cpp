// atn/ModelDraw_unk.cpp: GX drawing of the meshes of a model (file name invented). atn::Model
// (fn_8008E818) builds a DrawEntry_unk on the stack and calls fn_8009B93C; every visible node
// draws its parts with fn_8009D58C, which either queues a draw command in the camera (sorted
// later) or draws it at once with fn_8009DE60. All names are invented.
#include "atn/RenderSetting_unk.h"
#include "atn/Camera_unk.h"
#include "atn/GraphicsDevice.h"
#include "atn/GXDecl.h"
#include "atn/LH_Model.h"
#include "atn/Material_unk.h"
#include "atn/LayerShadow.h"
#include "atn/Shader_unk.h"
#include "atn/Sphere.h"
#include "atn/Texture_unk.h"
#include "game/GimmickCommon.h"
#include "math/Vec.h"
#include "std/new.h"
#include "atn/DrawHelper.h"
#include "atn/Scene.h"
#include "atn/RenderManager.h"
#include "atn/Layer3D.h"
#include "atn/ColorMatrixParam_unk.h"
#include "atn/ModelVtx_unk.h"
#include "atn/Array_unk.h"
#include "atn/FixedArray.h"
#include "macros.h"

// inferred: up to four lights sorted by distance (atn/LightUtil_unk.cpp). The two selectors are
// called here on uninitialized temporaries: they return the set by value (declared here as
// static members; include/atn/Light_unk.h declares them as members of an existing set, which
// gives the same symbols)
namespace atn {
struct Light;
}
typedef atn::Light Light_unk;
struct LightList_unk;
struct LightSet_unk {
    LightSet_unk();
    static LightSet_unk fn_8007A36C(LightList_unk* list, const atn::Vector3& pos, float radius, int arg);
    static LightSet_unk fn_8007A41C(LightList_unk* list);

    int mCount;
    Light_unk* mLight[4];
    float mDist[4];
};
extern "C" LightList_unk* lbl_8087EEF8;

extern "C" double cos(double x);
extern "C" double sin(double x);

extern "C" {
void GXLoadPosMtxImm(const float mtx[][4], unsigned int id);
void GXLoadNrmMtxImm(const float mtx[][4], unsigned int id);
void GXSetCurrentMtx(unsigned int id);
void GXSetChanMatColor(int chan, GXColor color);
void GXSetChanAmbColor(int chan, GXColor color);
void GXSetTevColor(int id, GXColor color);
void GXSetIndTexMtx(int id, const float offset[2][3], signed char scaleExp);
void GXSetTevAlphaIn(int stage, int a, int b, int c, int d);
void GXSetTevAlphaOp(int stage, int op, int bias, int scale, unsigned char clamp, int outReg);
void GXSetArray(int attr, const void* base, unsigned char stride);
void GXCallDisplayList(const void* list, unsigned int size);
}

// inferred: PSMTXInverse + transpose (normal matrix of a position matrix)
extern "C" void PSMTXInvXpose(const Mtx src, Mtx dst);
// inferred: texture matrix from scale, rotation (sin, cos) and translation
extern "C" void fn_800D5C84(float m[3][4], float sx, float sy, float c, float s, float tx, float ty);


// inferred: texture of a shader (12 bytes, ShaderTexEntry_unk of atn/Shader_unk.h)
struct DrawTexEntry_unk {
    int mId;
    int mIndex;
    TexStage_unk* mBind;
};

// inferred: colour channel of a material description (0x18 bytes)
struct DrawChan_unk {
    int m00; // inferred: channel id
    int m04; // inferred: lighting enabled
    unsigned char m08[0x10 - 0x08];
    int m10; // inferred: diffuse function
    int m14; // inferred: attenuation
};

struct DrawTexGen_unk {
    unsigned char m00[0x18];
    int m18; // inferred: texture matrix id
};

struct DrawTexMtxSrc_unk {
    unsigned char m00[0x10];
    int m10; // inferred: projection mode
    int m14;
    int m18;
};

// inferred: indirect texture matrix of a description (0x10 bytes)
struct DrawIndMtx_unk {
    int m00; // inferred: texture
    int m04;
    int m08;
    int m0C;
};

// inferred: TEV stage of a description (0x88 bytes)
// inferred: TEV stage of the description (atn::ShaderTevStage_unk of atn/Shader_unk.h)
struct DrawTevStage_unk {
    unsigned char m00[0x28];
    int m28; // inferred: colour op
    int m2C; // inferred: colour bias
    unsigned char m30[0x34 - 0x30];
    int m34; // inferred: colour clamp
    int m38; // inferred: colour register
    unsigned char m3C[0x88 - 0x3C];
};

// inferred: material description (atn::ShaderDesc_unk of atn/Shader_unk.h)
struct DrawDesc_unk {
    unsigned char m000[0x20];
    GXColor m020;
    unsigned char m024[0x54 - 0x24];
    GXColor m054;
    unsigned char m058[0x80 - 0x58];
    atn::FixedArray_unk<DrawChan_unk, 4> mChans;        // 0x080: inferred: colour channels
    atn::SimpleArray<void*> mTexInfos;                  // 0x0E4: inferred: texture stages (ShaderTexInfo_unk)
    atn::SimpleArray<DrawTexGen_unk*> mTexGens;         // 0x0EC: inferred: texture coordinates
    atn::SimpleArray<DrawTexMtxSrc_unk*> mTexMtxs;      // 0x0F4
    int m0FC;              // inferred: number of indirect matrices
    unsigned char m100[0x140 - 0x100];
    DrawIndMtx_unk m140[4];
    int m180_pad[4];
    int m190; // inferred: number of TEV stages
    DrawTevStage_unk m194[16]; // inferred: TEV stages
};

// inferred: shader of a material (ShaderTex_unk of atn/Shader_unk.h)
struct DrawShader_unk {
    atn::SimpleArray<DrawTexEntry_unk> mTextures;
    atn::SimpleArray<int> mOrder;
    DrawDesc_unk* mDesc;
};

static inline DrawShader_unk* GetShader_unk(Material_unk* mat) { return (DrawShader_unk*)mat->m08; }

// inferred: texture stage of id `id`, searched from `i` (name invented)
// inferred: stage of the texture `id` (the stages are sorted by id; `hint` goes on from the last one), or
// the one of the shader entry (name invented)
static inline TexStage_unk* NextStage_unk(const Material_unk* mat, int id, int& hint, const DrawTexEntry_unk* e) {
    int n = mat->m4A;
    for (; hint < n && mat->m0C[hint].mId < id; hint++) {
    }
    TexStage_unk* stage;
    if (hint < n && id == mat->m0C[hint].mId) {
        stage = &mat->m0C[hint];
        hint++;
    } else {
        stage = e->mBind;
    }
    return stage;
}
static inline TexStage_unk* FindStage_unk(Material_unk* mat, DrawTexEntry_unk* entry) {
    int i;
    int id = entry->mId;
    for (i = 0; i < mat->m4A && mat->m0C[i].mId < id; i++) {
    }
    if (i < mat->m4A && id == mat->m0C[i].mId) {
        return &mat->m0C[i];
    }
    return entry->mBind;
}


// inferred: mesh of a model (DrawArray_unk: atn/ModelVtx_unk.h)
struct DrawList_unk {
    unsigned char m00[0x10];
    unsigned int m10;
    void* m14;
};
struct DrawSubMesh_unk {
    unsigned char m00[0x10];
    int m10[10]; // inferred: matrix of each slot (-1 ends)
    unsigned char m38_pad[0x38 - 0x38];
    DrawList_unk* m38;
};
struct DrawMesh_unk {
    unsigned char m00[4];
    unsigned int m04;
    unsigned char m08[0x14 - 0x08];
    int m14; // inferred: matrix (-1: skinned)
    unsigned char m18[0x20 - 0x18];
    int m20;
    unsigned char m24[0x4C - 0x24];
    int m4C;
    DrawSubMesh_unk** m50;
    DrawArray_unk* m54;
};

// inferred: part of a node: material and mesh (12 bytes)
struct DrawPart_unk {
    int m00; // inferred: material
    int m04; // inferred: mesh
    int m08;
};
struct DrawNode_unk {
    unsigned char m00[0x10];
    const char* m10; // inferred: name
    unsigned char m14[0x18 - 0x14];
    int m18; // inferred: index
    unsigned char m1C[0x70 - 0x1C];
    int m70;
    DrawPart_unk* m74;
};
struct DrawModel_unk {
    unsigned char m00[0x40];
    DrawMesh_unk** m40;
    unsigned char m44[0x48 - 0x44];
    DrawNode_unk** m48;
    unsigned char m4C[0x50 - 0x4C];
    void* m50[1];
};

struct DrawRemap_unk {
    int mCount;
    int* mData;
};
struct DrawMaterials_unk {
    int mCount;
    Material_unk** mData;
};



// inferred: draw command of a mesh (include/atn/DrawCmd_unk.h)
inline DrawCmd_unk::DrawCmd_unk(unsigned int flags, Material_unk* mat, DrawMesh_unk* mesh, Mtx* mtx,
                                atn::Scene* lens, void* vtx, DrawArray_unk* arrays, DrawColor_unk color, void* m34, void* m38,
                                DrawCallback_unk cb)
    : m04(flags), m08(mat), m0C(mesh), m10(lens), m14(mtx), m18(vtx), m1C(arrays), m20(0), m24(color), m34(m34),
      m38(m38), mFunc1(cb.mFunc1), mFunc2(cb.mFunc2), mArg1(cb.mArg1),
      mArg2(cb.mArg2) {}
extern "C" void fn_800BC438(DrawCmd_unk* cmd); // inferred: computes the sort key


template <class T, int N>
inline void DrawQueue_unk<T, N>::push_back(const T& v) {
    new (&mData[mSize]) T(v);
    mSize++;
}


// inferred: queues a draw command (inlined)
inline void atn::RenderManager::Push_unk(const DrawCmd_unk& cmd) {
    DrawSortKey_unk key = {cmd.m00, mCmds.mSize};
    mKeys.push_back(key);
    mCmds.push_back(cmd);
}

extern "C" atn::RenderConfig* lbl_8087EFA8; // inferred: render options

// inferred: render state cache (lbl_8087EEE0)
namespace atn {
struct GraphicsDevice_unk;
}
extern "C" atn::GraphicsDevice_unk* lbl_8087EEE0;

// inferred: default textures (lbl_8087EEB0)

extern "C" unsigned char lbl_8087EFB0; // inferred: shadow pass
extern "C" ShaderManager_unk* lbl_8087EFE0;
extern "C" float lbl_8087D81C;


#include "atn/DrawEntry_unk.h"

extern "C" {
void fn_8009B93C(DrawEntry_unk* entry);
void fn_8009B9E8(Material_unk* mat, DrawMesh_unk* mesh, DrawSubMesh_unk* sub, Mtx* mtx, int* cache);
void fn_8009BB9C(Material_unk* mat, DrawMesh_unk* mesh, Mtx* mtx);
void fn_8009BF3C(DrawMesh_unk* mesh, Material_unk* mat, atn::Scene* lens, DrawColor_unk* color);
void fn_8009C508(const Material_unk* mat);
void fn_8009C688(const Material_unk* mat);
void fn_8009C84C(Material_unk* mat);
void fn_8009CC28(DrawMesh_unk* mesh, Material_unk* mat, DrawShader_unk* shader, int flag, float dist);
void fn_8009D1A4(Material_unk* mat);
void fn_8009D58C(DrawEntry_unk* entry, DrawNode_unk* node, DrawPart_unk* part, int visible);
void fn_8009DCE0(const Material_unk* mat);
void fn_8009DE60(DrawCmd_unk* cmd, float dist);
void fn_8009E448(DrawEntry_unk* entry, DrawNode_unk* root);
}

static float sFogStart_unk = 0.8f; // inferred: start of the fog (ratio of its distance)
// inferred: explicitly zero-initialised (they come before the guards of fn_8009D1A4 in .sbss)
static unsigned char sShadowRecv_unk = 0; // inferred: shadow receiver
static unsigned char sSecondPass_unk = 0; // inferred: second pass of the transparent parts
static Material_unk* sLastMat_unk = 0; // inferred: last material
static int sMipLoaded_unk = 0; // inferred: the mip test textures are loaded

// inferred: is the texture loaded (inline of the texture class)
static inline int TexReady_unk(atn::Texture_unk* t) {
    return t->mImage != 0 ||
           (((atn::Texture*)t)->fn_800D59B8() == 0 && t->m20.fn_80473EFC() == 3);
}

// inferred: float cosine and sine (names invented)
static inline float CosF_unk(float x) {
    return (float)cos(x);
}
static inline float SinF_unk(float x) {
    return (float)sin(x);
}

// inferred: texture matrix of a UV transform
static inline void UvMtx_unk(Mtx m, TexUv_unk* uv) {
    float sx = uv != 0 ? uv->mScaleU : TexUv_unk::sScaleU;
    float sy = uv != 0 ? uv->mScaleV : TexUv_unk::sScaleV;
    float tx = uv != 0 ? uv->mTransU : TexUv_unk::sTransU;
    float ty = uv != 0 ? uv->mTransV : TexUv_unk::sTransV;
    float rot = uv != 0 ? uv->mRot : TexUv_unk::sRot;
    if (rot != 0.0f) {
        fn_800D5C84(m, sx, sy, SinF_unk(rot), CosF_unk(rot), tx, ty);
    } else {
        m[0][0] = sx;
        m[0][1] = 0.0f;
        m[0][2] = 0.0f;
        m[0][3] = sx * -tx;
        m[1][0] = 0.0f;
        m[1][1] = sy;
        m[1][2] = 0.0f;
        m[1][3] = sy * (ty - 1.0f) + 1.0f;
        m[2][0] = 0.0f;
        m[2][1] = 0.0f;
        m[2][2] = 1.0f;
        m[2][3] = 0.0f;
    }
}

static inline unsigned char SwapR_unk(SwapTable_unk c) { return c.r; }
static inline unsigned char SwapG_unk(SwapTable_unk c) { return c.g; }
static inline unsigned char SwapB_unk(SwapTable_unk c) { return c.b; }
static inline unsigned char SwapA_unk(SwapTable_unk c) { return c.a; }

// inferred: matrix copy through one more inline level (as atn::VecAssign_unk: gives the r4/r5 order of the
// original)
static inline void MtxAssign_unk(atn::Matrix3x4& dst, const atn::Matrix3x4& src) {
    dst = src;
}

void fn_8009B93C(DrawEntry_unk* entry) {
    atn::Matrix3x4 view;
    MtxAssign_unk(view, atn::RenderManager::instance_->mCamera.mView);
    if ((entry->m04 & 0x20000) && lbl_8087EFB0 == 0) {
        sSecondPass_unk = 1;
        fn_8009E448(entry, entry->m0C->m48[0]);
        sSecondPass_unk = 0;
    }
    fn_8009E448(entry, entry->m0C->m48[0]);
}

// inferred: position, normal and texture matrices of a joint (name invented)
static inline void LoadBone_unk(Mtx* mtx, int idx, int id) {
    MtxPtr m = mtx[idx];
    GXLoadPosMtxImm(m, id);
    Mtx n;
    PSMTXInvXpose(m, n);
    n[0][3] = 0.0f;
    n[1][3] = 0.0f;
    n[2][3] = 0.0f;
    GXLoadNrmMtxImm(n, id);
    GXLoadTexMtxImm(n, id + 30, 0);
}
void fn_8009B9E8(Material_unk* mat, DrawMesh_unk* mesh, DrawSubMesh_unk* sub, Mtx* mtx, int* cache) {
    if (mesh->m14 != -1) {
        mtx += mesh->m14;
        GXLoadPosMtxImm(*mtx, 0);
        Mtx n;
        PSMTXInvXpose(*mtx, n);
        n[0][3] = 0.0f;
        n[1][3] = 0.0f;
        n[2][3] = 0.0f;
        GXLoadNrmMtxImm(n, 0);
        GXLoadPosMtxImm(n, 3);
        GXSetCurrentMtx(0);
    } else if ((sShadowRecv_unk == 0 && lbl_8087EFB0 != 0) || lbl_8087EFA8->m234 != 0) {
        for (int i = 0; i < 10; i++) {
            int idx = sub->m10[i];
            if (idx == -1) {
                break;
            }
            if (idx != cache[i]) {
                cache[i] = idx;
                GXLoadPosMtxImm(mtx[idx], i * 3);
            }
        }
    } else {
        for (int i = 0; i < 10; i++) {
            int idx = sub->m10[i];
            if (idx == -1) {
                break;
            }
            if (idx != cache[i]) {
                cache[i] = idx;
                LoadBone_unk(mtx, idx, i * 3);
            }
        }
    }
}

// inferred: name invented
static inline void Swap_unk(float& a, float& b) {
    float t = a;
    a = b;
    b = t;
}

// inferred: pointers in objects of one member: the original gives them the last saved registers (r23 and r22), behind
// the parameters and the offset of the loop; names invented
struct DrawDescRef_unk {
    DrawDesc_unk* p;
};
struct DrawMtxRef_unk {
    atn::Matrix3x4* p;
};

// inferred: as FindStage_unk, with the counter of the caller and the stage in a local (registers of the count and of the
// address of the stage, r3 and r6); name invented
static inline TexStage_unk* SearchStage_unk(int& i, Material_unk* mat, DrawTexEntry_unk* entry) {
    TexStage_unk* stage;
    int n = mat->m4A;
    int id = entry->mId;
    for (i = 0; i < n && (stage = &mat->m0C[i], stage->mId < id); i++) {
    }
    if (i < n && id == mat->m0C[i].mId) {
        return &mat->m0C[(unsigned int)i];
    }
    return entry->mBind;
}

// inferred: the projected modes (1-4) come after the mode-0 block as in the original
void fn_8009BB9C(Material_unk* mat, DrawMesh_unk* mesh, Mtx* mtx) {
    int texMtx = 0x40;
    int i;
    DrawTexMtxSrc_unk* src;
    i = 0;
    Mtx uvm;
    atn::Matrix3x4 m;
    DrawMtxRef_unk rot;
    rot.p = &m;
    DrawDescRef_unk desc;
    desc.p = ((DrawShader_unk*)mat->m08)->mDesc;
    for (; i < desc.p->mTexGens.mSize; i++) {
        int j;
        src = desc.p->mTexMtxs.GetData_unk()[i];
        DrawTexGen_unk* gen = desc.p->mTexGens.mData[i];
        int n = ((DrawShader_unk*)mat->m08)->mOrder.mData[i];
        DrawTexEntry_unk* tx = ((DrawShader_unk*)mat->m08)->mTextures.mData;
        TexStage_unk* stage = SearchStage_unk(j, mat, &tx[n]);
        UvMtx_unk(uvm, stage->mUv);
        int mode = src->m10;
        int skinned = mesh->m14 == -1;
        if (mode < 1 || mode > 4) {
            if (mode == 0) {
                if (skinned == 0) {
                    GXLoadTexMtxImm(uvm, gen->m18, 1);
                } else {
                    GXLoadTexMtxImm(uvm, texMtx, 0);
                    texMtx += 3;
                }
            }
        } else {
            if (skinned == 0) {
                if (mode != 4) {
                    m = *(atn::Matrix3x4*)&mtx[mesh->m14];
                    m.m[0][3] = 0.0f;
                    m.m[1][3] = 0.0f;
                    m.m[2][3] = 0.0f;
                    GXLoadTexMtxImm(rot.p->m, gen->m18, 0);
                } else {
                    GXLoadTexMtxImm(mtx[mesh->m14], gen->m18, 0);
                }
            }
            atn::Matrix3x4 proj = atn::RenderManager::instance_->fn_800C0900(src->m10, src->m14, src->m18, 0);
            Swap_unk(uvm[0][2], uvm[0][3]);
            Swap_unk(uvm[1][2], uvm[1][3]);
            Mtx out;
            PSMTXConcat(uvm, proj.m, out);
            GXLoadTexMtxImm(out, texMtx, 0);
            texMtx += 3;
        }
    }
}

// inferred: paired-single cuantizado a mano (GQR6), ejemplo 0x8009C05C; excepcion aprobada 2026-10-22
// (GQR6 = u8 load/store without scale; the value goes through a parameter, as in the original)
static inline void SetGQR6_unk(register unsigned int gqr) {
    asm {
        mtspr 0x396, gqr
    }
}

// inferred: float colour (0..1) to GXColor
static inline GXColor ToGXColor_unk(const float* c) {
    GXColor k = {(unsigned char)(255.0f * c[0]), (unsigned char)(255.0f * c[1]), (unsigned char)(255.0f * c[2]),
                 (unsigned char)(255.0f * c[3])};
    return k;
}

// inferred: material and ambient colours of a material: mc = mat->m18 / 255 * color * 255 and
// ac = lens->m0C * (mat->m1C / 255) * 255. Its locals are laid out in ascending order (an inline in
// the original). The register pointers are declared first so that the compiler sets them up before
// the conversions (in a separate helper with parameters they are set up after them).
static inline void SetMatColor_unk(Material_unk* mat, atn::Scene* lens, DrawColor_unk* color) {
    GXColor mc = mat->mColor;
    GXColor ac;
    GXColor src = mat->m1C;
    float amb[4];
    register float* pamb = amb;
    register GXColor* pmc = &mc;
    register GXColor* pac = &ac;
    register DrawColor_unk* pcolor = color;
    register atn::Scene* plens = lens;
    amb[0] = (float)src.r / 255.0f;
    amb[1] = (float)src.g / 255.0f;
    amb[2] = (float)src.b / 255.0f;
    amb[3] = (float)src.a / 255.0f;
    register float scale = 255.0f;
    // inferred: paired-single cuantizado a mano (GQR6), ejemplo 0x8009C05C; excepcion aprobada 2026-10-22
    // Fixed registers f2-f9 as in the original (the compiler keeps its temporaries out of them).
    SetGQR6_unk(0x40004);
    register float inv = 1.0f / 255.0f;
    asm {
        psq_l fp2, 0x0(pmc), 0, 6
        psq_l fp3, 0x2(pmc), 0, 6
        ps_muls0 fp2, fp2, inv
        psq_l fp4, 0x0(pcolor), 0, 0
        ps_muls0 fp3, fp3, inv
        psq_l fp5, 0x8(pcolor), 0, 0
        psq_l fp6, 0xc(plens), 0, 0
        ps_mul fp2, fp2, fp4
        psq_l fp8, 0x0(pamb), 0, 0
        ps_mul fp3, fp3, fp5
        psq_l fp7, 0x14(plens), 0, 0
        psq_l fp9, 0x8(pamb), 0, 0
        ps_mul fp6, fp6, fp8
        ps_muls0 fp2, fp2, scale
        ps_mul fp7, fp7, fp9
        ps_muls0 fp3, fp3, scale
        ps_muls0 fp6, fp6, scale
        ps_muls0 fp7, fp7, scale
        psq_st fp2, 0x0(pmc), 0, 6
        psq_st fp3, 0x2(pmc), 0, 6
        psq_st fp6, 0x0(pac), 0, 6
        psq_st fp7, 0x2(pac), 0, 6
    }
    GXSetChanMatColor(4, mc);
    if (mat->m4E == 1) {
        GXSetTevKColor(1, mc);
    } else {
        GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
        GXSetTevKColor(1, white);
    }
    GXSetTevKColor(2, ToGXColor_unk(&lens->mLS.r));
    GXSetChanAmbColor(4, ac);
    if (mat->m4C) {
        atn::GraphicsDevice_unk* rs = lbl_8087EEE0;
        rs->fn_8007642C(0, (atn::Light*)((const atn::Scene*)lens)->GetLight(0));
    }
}

// inferred: fixed colours of a material (an inline in the original: its locals are laid out like those
// of SetMatColor_unk; mat->m20, m3C and m40 are read before the stores, as in the original)
static inline void SetMatTev_unk(Material_unk* mat) {
    DrawDesc_unk* desc = ((DrawShader_unk*)mat->m08)->mDesc;
    GXColor matColor = mat->m20;
    sLastMat_unk = mat;
    GXSetChanMatColor(5, matColor);
    GXSetChanAmbColor(5, desc->m020);
    int r = mat->m3C;
    int g = mat->m40;
    GXColor k = ((DrawShader_unk*)mat->m08)->mDesc->m054;
    k.r = r;
    k.g = g;
    GXSetTevKColor(0, k);
    GXSetTevColor(1, mat->mTevColor[0]);
    GXSetTevColor(2, mat->mTevColor[1]);
    GXSetTevColor(3, mat->mTevColor[2]);
}

void fn_8009BF3C(DrawMesh_unk* mesh, Material_unk* mat, atn::Scene* lens, DrawColor_unk* color) {
    if (mat == 0) {
        sLastMat_unk = 0;
        return;
    }
    if (mat->m14_20) {
        atn::RenderManager::instance_->fn_800C06B0(&lens->mFog);
    } else {
        atn::RenderManager::instance_->fn_800C08B0();
    }
    if (mat == sLastMat_unk && lbl_8087EFA8->m3A0 != 0) {
        fn_8009DCE0(mat);
        SetMatColor_unk(mat, lens, color);
        return;
    }
    SetMatTev_unk(mat);
    SetMatColor_unk(mat, lens, color);
    fn_8009C508(mat);
    fn_8009C688(mat);
    fn_8009C84C(mat);
    atn::GraphicsDevice_unk* rs = lbl_8087EEE0;
    rs->fn_80076A28(&mat->mState);
    GXSetTevSwapModeTable(3, SwapR_unk(mat->m38), SwapG_unk(mat->m38), SwapB_unk(mat->m38), SwapA_unk(mat->m38));
    if (atn::RenderManager::instance_->m2F8 == 4 && (int)mat->m14_19 == 1) {
        rs->fn_80076760(6, 2);
    }
    lbl_8087EEE0->fn_800761A8();
}

// inferred: channel id (name invented)
static inline int ChanOf_unk(const DrawChan_unk* ch) {
    return ch->m00;
}

void fn_8009C508(const Material_unk* mat) {
    DrawDesc_unk* desc = ((DrawShader_unk*)mat->m08)->mDesc;
    for (int i = 0; i < (int)desc->mChans.mSize; i++) {
        DrawChan_unk* ch = &desc->mChans[i];
        int attn = 1;
        if (ch->m14 == 0) {
            attn = 0;
        }
        unsigned int mask = 1;
        int enable = 0;
        if (mat->m4C == -1 || ((unsigned int)(ch->m00 - 2) <= 1)) {
            enable = ch->m04 != 0;
        } else if (mat->m4C == 3) {
            enable = 1;
        } else if (attn == 0 && (mat->m4C & 2)) {
            enable = 1;
        }
        if (lbl_8087EFA8->m208 != 0) {
            enable = 0;
        }
        if (enable) {
            LightSet_unk lights = LightSet_unk::fn_8007A41C(lbl_8087EEF8);
            const LightSet_unk& set = lights;
            for (int j = 0; j < set.mCount; j++) {
                mask |= 1 << (j + 2);
                lbl_8087EEE0->fn_8007642C(j + 2, set.mLight[j]);
            }
        }
        int matSrc;
        int ambSrc;
        if ((ChanOf_unk(ch) & 1) == 0) {
            matSrc = mat->m4E;
            ambSrc = mat->m50;
        } else {
            matSrc = mat->m4F;
            ambSrc = mat->m51;
        }
        GXSetChanCtrl(ch->m00, enable, ambSrc, matSrc, attn ? mask : 2, ch->m10, attn);
    }
}

void fn_8009C688(const Material_unk* mat) {
    DrawShader_unk* shader = (DrawShader_unk*)mat->m08;
    int id;
    int hint = 0;
    unsigned int n = shader->mTextures.mSize;
    for (int i = 0; i < n; i++) {
        id = shader->mTextures[i].mId;
        void* tex = 0;
        switch (id) {
        case 0x14:
            tex = atn::RenderManager::instance_->fn_800C0A8C();
            break;
        case 0x16:
            tex = atn::RenderManager::instance_->fn_800C0A98();
            break;
        case 0x15:
            tex = &atn::RenderManager::instance_->m74C;
            break;
        default: {
            TexStage_unk* stage = NextStage_unk(mat, id, hint, &shader->mTextures[i]);
            if (stage != 0) {
                atn::Texture_unk* t = stage->mTexture;
                if (t != 0 && TexReady_unk(t)) {
                    tex = stage->mTexture;
                } else if (shader->mTextures[i].mBind != 0) {
                    tex = shader->mTextures[i].mBind->mTexture;
                }
            }
            break;
        }
        }
        if (id == 0xB && lbl_8087EFA8->m028 != 0) {
            tex = &lbl_8087EEB0->m40;
        }
        if (tex == 0) {
            tex = &lbl_8087EEB0->m10;
        }
        lbl_8087EEE0->fn_800763C0(shader->mTextures[i].mIndex, (atn::Texture*)tex);
    }
}

static inline const float& MaxRef_unk(const float& a, const float& b) { return a < b ? b : a; }

void fn_8009C84C(Material_unk* mat) {
    DrawShader_unk* shader = GetShader_unk(mat);
    DrawDesc_unk* desc = shader->mDesc;
    for (int i = 0; i < desc->m0FC; i++) {
        DrawIndMtx_unk im = desc->m140[i];
        int hint = 0;
        int k = shader->mOrder[im.m00];
        int id = ((DrawShader_unk*)mat->m08)->mTextures[k].mId;
        TexStage_unk* stage = NextStage_unk(mat, id, hint, &((DrawShader_unk*)mat->m08)->mTextures[k]);
        Mtx uvm;
        UvMtx_unk(uvm, stage->mIndUv);
        float m[2][3];
        m[0][0] = uvm[0][0];
        m[0][1] = uvm[0][1];
        m[0][2] = uvm[0][2];
        m[1][0] = uvm[1][0];
        m[1][1] = uvm[1][1];
        m[1][2] = uvm[1][2];
        int scale = 0;
        int first = 1;
        int again;
        do {
            again = 0;
            float mx = m[0][0];
            for (int r = 0; r < 2; r++) {
                for (int c = 0; c < 3; c++) {
                    mx = MaxRef_unk(mx, m[r][c]);
                }
            }
            if (mx >= 1.0f || mx < -1.0f) {
                again = 1;
                for (int r = 0; r < 2; r++) {
                    for (int c = 0; c < 3; c++) {
                        m[r][c] *= 0.5f;
                    }
                }
                if (first == 0) {
                    scale++;
                }
                first = 0;
            }
        } while (again);
        GXSetIndTexMtx(i + 1, m, scale);
    }
}

void fn_8009CC28(DrawMesh_unk* mesh, Material_unk* mat, DrawShader_unk* shader, int flag, float dist) {
    atn::RenderManager::instance_->fn_800C08B0();
    atn::RenderConfig* p = lbl_8087EFA8;
    float c[4];
    c[0] = p->m104.mColor.r;
    c[1] = p->m104.mColor.g;
    c[2] = p->m104.mColor.b;
    c[3] = p->m104.mColor.a;
    int mode = p->m104.mMode;
    if (atn::RenderManager::instance_->mScene->mShadowSet != 0) {
        c[0] = atn::RenderManager::instance_->mScene->mShadow.mColor.r;
        c[1] = atn::RenderManager::instance_->mScene->mShadow.mColor.g;
        c[2] = atn::RenderManager::instance_->mScene->mShadow.mColor.b;
        c[3] = atn::RenderManager::instance_->mScene->mShadow.mColor.a;
        mode = atn::RenderManager::instance_->mScene->mShadow.mMode;
    }
    float t = 0.0f;
    float start = p->m104.mCullDist * sFogStart_unk;
    if (dist > start) {
        t = (dist - start) / (p->m104.mCullDist - start);
    }
    c[0] = (1.0f - c[0]) * (1.0f - t);
    c[1] = (1.0f - c[1]) * (1.0f - t);
    c[2] = (1.0f - c[2]) * (1.0f - t);
    if (mode == 1) {
        c[3] = 1.0f;
        c[0] = 1.0f - c[0];
        c[1] = 1.0f - c[1];
        c[2] = 1.0f - c[2];
    }
    GXColor col = ToGXColor_unk(c);
    int on = flag == 0;
    if (on) {
        on = mat->m14_0;
    }
    sShadowRecv_unk = on != 0;
    GXSetChanMatColor(4, col);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 2, 2);
    atn::GraphicsDevice_unk* rs = lbl_8087EEE0;
    if (on) {
        rs->fn_80076760(3, 1);
        rs->fn_80076760(0, 1);
        rs->fn_80076760(1, 4);
        rs->fn_80076760(2, 0x40);
        rs->fn_800761A8();
        TexStage_unk* stage = mat->fn_80080528(3);
        if (stage == 0) {
            stage = mat->fn_80080528(0);
        }
        rs->fn_800763C0(0, stage->mTexture);
        Mtx uvm;
        UvMtx_unk(uvm, stage->mUv);
        bool skinned = mesh->m14 == -1;
        GXSetNumTevStages(1);
        GXSetNumTexGens(1);
        GXSetTevSwapModeTable(3, SwapR_unk(mat->m38), SwapG_unk(mat->m38), SwapB_unk(mat->m38), SwapA_unk(mat->m38));
        GXSetTevSwapMode(0, 0, 3);
        GXSetTevOrder(0, 0, 0, 4);
        GXSetTevColorIn(0, 15, 15, 15, 10);
        GXSetTevColorOp(0, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(0, 7, 7, 7, 4);
        GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
        if (!skinned) {
            GXLoadTexMtxImm(uvm, 0x1E, 1);
            GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
        } else {
            GXLoadTexMtxImm(uvm, 0x40, 0);
            GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x40);
        }
    } else {
        rs->fn_80076760(3, 0);
        rs->fn_80076760(0, 0);
        rs->fn_800761A8();
        GXSetNumTevStages(1);
        GXSetNumTexGens(0);
        GXSetTevSwapMode(0, 0, 0);
        GXSetTevOp(0, 4);
        GXSetTevOrder(0, 0xFF, 0xFF, 4);
    }
}

// inferred: mip test draw (texture of the size of the first texture stage)
void fn_8009D1A4(Material_unk* mat) {
    GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    GXSetChanMatColor(4, white);
    GXSetChanMatColor(5, white);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 2, 2);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 0xFF);
    GXSetTevOp(0, 3);
    GXSetNumTexGens(1);
    GXSetTevOrder(0, 0, 0, 0xFF);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    static atn::Texture_unk sMip64;
    static atn::Texture_unk sMip128;
    static atn::Texture_unk sMip256;
    static atn::Texture_unk sMip512;
    static atn::Texture_unk sMip1024;
    if (sMipLoaded_unk == 0) {
        sMipLoaded_unk = 1;
        sMip64.fn_800D594C("common/mip64.texture");
        sMip128.fn_800D594C("common/mip128.texture");
        sMip256.fn_800D594C("common/mip256.texture");
        sMip512.fn_800D594C("common/mip512.texture");
        sMip1024.fn_800D594C("common/mip1024.texture");
    }
    TexStage_unk* stage;
    atn::Texture_unk* t;
    int width = 0;
    for (int i = 0; i < ((DrawShader_unk*)mat->m08)->mDesc->mTexInfos.mSize; i++) {
        stage = &mat->m0C[i];
        if (stage->mId == 0) {
            t = stage->mTexture;
            if (TexReady_unk(t)) {
                width = GXGetTexObjWidth(&stage->mTexture->mObj);
            }
            break;
        }
    }
    atn::Texture_unk* tex;
    if (width > 512) {
        tex = &sMip1024;
    } else if (width > 256) {
        tex = &sMip512;
    } else if (width > 128) {
        tex = &sMip256;
    } else if (width > 64) {
        tex = &sMip128;
    } else {
        tex = &sMip64;
    }
    atn::RenderConfig* p = lbl_8087EFA8;
    int aniso = p->m224;
    int edge = 0;
    if (aniso != 0) {
        edge = p->m228;
    }
    float bias = p->m22C;
    int levels = tex->mImage != 0 ? tex->m2F : tex->m20.fn_80478198();
    GXInitTexObjLOD(&tex->mObj, 5, 1, 0.0f, levels - 1, bias, 0, edge, aniso);
    lbl_8087EEE0->fn_800763C0(0, tex);
}

static inline int IsShadowA_unk(DrawEntry_unk* entry, unsigned int mask) {
    return (mask & 1) == 1 && (entry->m04 & 0x100) == 0x100;
}
static inline int IsShadowB_unk(DrawEntry_unk* entry, unsigned int mask) {
    return (mask & 2) == 2 && (entry->m04 & 8) == 8;
}

// inferred: the command queue is full (name invented)
static inline int IsFull_unk(const atn::RenderManager* rm) {
    return rm->mCmds.mSize >= 0x1000;
}

// inferred: queues or draws a mesh of a model
void fn_8009D58C(DrawEntry_unk* entry, DrawNode_unk* node, DrawPart_unk* part, int visible) {
    int sort;
    int index;
    DrawRemap_unk* remap = entry->m24;
    if (remap->mCount != 0) {
        index = remap->mData[part->m00];
    } else {
        index = part->m00;
    }
    DrawMesh_unk* mesh = entry->m0C->m40[part->m04];
    Material_unk* mat;
    if (index >= 0) {
        if (entry->m4C != 0 && entry->m4C[index] == 0) {
            return;
        }
        mat = entry->m20->mData[index];
    } else {
        mat = (Material_unk*)lbl_8087EFE0->fn_800C607C(index);
    }
    if (mat == 0) {
        return;
    }
    if (sSecondPass_unk != 0 && (mat->m48 & 2u) != 2u) {
        return;
    }
    atn::IRenderLayer* pass = atn::RenderManager::instance_->mLayers[atn::RenderManager::instance_->m2F8];
    const unsigned char m = mat->m49;
    if (lbl_8087EFB0 == 0) {
        if (m != (m & (unsigned int)pass->m0C)) {
            return;
        }
    }
    unsigned int flags = 0;
    if (mesh->m14 == -1) {
        flags |= 1;
    }
    atn::RenderConfig* p = lbl_8087EFA8;
    if (p->m148 != 0) {
        flags |= 4;
    } else {
        int ef = entry->m04;
        if (((ef & 8) == 8 && p->m104.mEnabled != 0) || p->m13C != 0) {
            if (visible) {
                if (p->m184 != 0) {
                    flags |= 2;
                } else if (p->m188 != 0) {
                    flags |= 0x10;
                } else if ((ef & 0x8000) == 0x8000 || (mat->m48 & 1u) == 1u) {
                    flags |= 0x10;
                } else {
                    flags |= 2;
                }
            }
            if (p->m134 != 0) {
                flags &= ~2;
            }
        } else if ((ef & 0x100) == 0x100 && p->m144 != 0) {
            flags |= 4;
        }
    }
    if (p->m2F8 != 0) {
        int a;
        int b;
        atn::Scene* lens;
        unsigned int mask;
        lens = entry->m84;
        a = 1;
        b = 1;
        mask = lens->mLightMask;
        if (!IsShadowA_unk(entry, mask) && !IsShadowB_unk(entry, mask)) {
            b = 0;
        }
        if (b == 0 && (entry->m04 & 0x100000) != 0x100000) {
            a = 0;
        }
        int c = 0;
        if (a != 0 && (entry->m04 & 0x200000) != 0x200000) {
            c = 1;
        }
        if (c != 0 && lens->GetLight_unk() != 0) {
            flags |= 8;
        }
    }
    if ((entry->m04 & 0x80000) == 0x80000) {
        flags |= 0x20;
        if ((flags & 8) && (flags & 4)) {
            flags &= ~4;
        }
    }
    flags &= (unsigned int)pass->m10;
    if (entry->m58 != 0) {
        flags |= 0x40;
    }
    DrawArray_unk* arrays;
    if (mesh->m04 >= 2) {
        arrays = mesh->m54;
    } else {
        arrays = (DrawArray_unk*)entry->m08->fn_8047614C(part->m04);
    }
    if (lbl_8087EFB0 == 0) {
        sort = mat->m44;
    } else {
        sort = 0;
    }
    DrawCmd_unk cmd(flags, mat, mesh, entry->m14, entry->m84, entry->m08->fn_80476170(part->m04), arrays,
                    *entry->m1C, (void*)entry->m98, &lbl_8087D81C, entry->m88);
    fn_800BC438(&cmd);
    cmd.m38 = entry->m0C->m50[part->m00];
    float dist = 0.0f;
    if (lbl_8087EFB0 != 0) {
        atn::LayerShadow* shadow = (atn::LayerShadow*)atn::RenderManager::instance_->mLayers[3];
        dist = (shadow->mCamera.mPos - entry->m30.mCenter).Length_unk();
    }
    if (flags & 4) {
        cmd.m20 = entry->m5C != 0 ? entry->m5C : entry->m84->fn_800C258C(&entry->m30.mCenter);
    }
    atn::RenderManager* scene = atn::RenderManager::instance_;
    int queue = 0;
    if (scene->m954 != 0 && IsFull_unk(scene) == 0) {
        queue = 1;
    }
    if (queue && (lbl_8087EFA8->m398 != 0 || scene->m2F8 == 8)) {
        atn::RenderManager::instance_->Push_unk(cmd);
    } else if (sort > 0) {
        atn::RenderManager::instance_->Push_unk(cmd);
    } else {
        fn_8009DE60(&cmd, dist);
    }
}

void fn_8009DCE0(const Material_unk* mat) {
    int index;
    int id;
    DrawShader_unk* shader = (DrawShader_unk*)mat->m08;
    int hint = 0;
    for (int i = 0; i < shader->mTextures.size(); i++) {
        id = shader->mTextures[i].mId;
        index = shader->mTextures[i].mIndex;
        if (id == 0xB) {
            TexStage_unk* stage = NextStage_unk(mat, id, hint, &shader->mTextures[i]);
            atn::Texture_unk* t;
            void* tex = 0;
            if (stage != 0) {
                t = stage->mTexture;
                if (t != 0 && TexReady_unk(t)) {
                    tex = stage->mTexture;
                } else if (shader->mTextures[i].mBind != 0) {
                    tex = shader->mTextures[i].mBind->mTexture;
                }
            }
            if (id == 0xB && lbl_8087EFA8->m028 != 0) {
                tex = &lbl_8087EEB0->m40;
            }
            if (tex == 0) {
                tex = &lbl_8087EEB0->m10;
            }
            lbl_8087EEE0->fn_800763C0(index, (atn::Texture*)tex);
        }
    }
}

// inferred: sets a vertex array of the list (inline: the attribute is loaded again for the call)
static inline void SetArray_unk(const DrawArray_unk* a) {
    GXSetArray(a->m00, a->m04, a->m08);
}

// inferred: draws a mesh command (shader declared first: its register is r31, though loaded last)
void fn_8009DE60(DrawCmd_unk* cmd, float dist) {
    DrawShader_unk* shader;
    int flags;
    Material_unk* mat = cmd->m08;
    flags = cmd->m04;
    DrawMesh_unk* mesh = cmd->m0C;
    void* vtx = cmd->m18;
    DrawArray_unk* arrays = cmd->m1C;
    atn::Scene* lens = cmd->m10;
    Mtx* mtx = cmd->m14;
    shader = (DrawShader_unk*)mat->m08;
    atn::RenderManager::instance_->fn_800BDB40(lens);
    if (cmd->mFunc1 != 0) {
        cmd->mFunc1(cmd->mArg1, cmd->mArg2);
    }
    if (lbl_8087EFB0 != 0) {
        fn_8009CC28(mesh, mat, shader, (flags >> 6) & 1, dist);
    } else if (lbl_8087EFA8->m234 != 0) {
        fn_8009D1A4(mat);
    } else {
        fn_8009BF3C(mesh, mat, lens, &cmd->m24);
        if ((flags & 0x20) == 0x20 && (*(unsigned int*)cmd->m34 & 2)) {
            atn::GraphicsDevice_unk* rs = lbl_8087EEE0;
            rs->fn_80076760(0, 1);
            rs->fn_80076760(1, 4);
            rs->fn_80076760(2, 0xC0);
            rs->fn_800761A8();
        }
        void* light = cmd->m20;
        if (mesh->m20 != -1) {
            lbl_8087EFA8->m18C = 0;
        } else {
            lbl_8087EFA8->m18C = 1;
        }
        lbl_8087EEE0->fn_80074EC8((const atn::ShaderDesc_unk*)shader->mDesc, flags, (CharaLightData_unk*)light, lens->GetLight_unk(),
                                  (atn::ShadowMap_unk*)cmd->m34);
        DrawDesc_unk* desc = shader->mDesc;
        int last = desc->m190 - 1;
        DrawTevStage_unk* st = &desc->m194[last];
        GXSetTevColorOp(last, st->m28, st->m2C, mat->m34, st->m34, st->m38);
    }
    lbl_8087EEE0->fn_80076BE4((const atn::VtxFormat_unk*)vtx);
    for (; arrays->m00 != 0xFF; arrays++) {
        SetArray_unk(arrays);
    }
    if (lbl_8087EFB0 == 0 && lbl_8087EFA8->m234 == 0) {
        fn_8009BB9C(mat, mesh, mtx);
    }
    int cache[10];
    for (int i = 0; i < 10; i++) {
        cache[i] = -1;
    }
    if (sSecondPass_unk != 0) {
        atn::GraphicsDevice_unk* rs = lbl_8087EEE0;
        rs->fn_80076760(0xB, 0);
        rs->fn_80076760(8, 1);
        rs->fn_80076760(9, 2);
        rs->fn_80076760(10, 1);
        rs->fn_800761A8();
        for (int i = 0; i < mesh->m4C; i++) {
            DrawSubMesh_unk* sub = mesh->m50[i];
            fn_8009B9E8(mat, mesh, sub, mtx, cache);
            GXCallDisplayList(sub->m38->m14, sub->m38->m10);
        }
        rs->fn_80076A28(&mat->mState);
        rs->fn_800761A8();
    } else {
        for (int i = 0; i < mesh->m4C; i++) {
            DrawSubMesh_unk* sub = mesh->m50[i];
            fn_8009B9E8(mat, mesh, sub, mtx, cache);
            GXCallDisplayList(sub->m38->m14, sub->m38->m10);
        }
    }
    if (cmd->mFunc2 != 0) {
        cmd->mFunc2(cmd->mArg1, cmd->mArg2);
    }
    sShadowRecv_unk = 0;
}


// inferred: the column lengths through ColLen_unk (z first, as MaxScale_unk of gmk/ArenaFloor.cpp) and the callbacks
// copied member by member (one word at a time in the original)
// inferred: length of a column of a matrix (name invented, as in gmk/ArenaFloor.cpp)
static inline float ColLen_unk(const Mtx m, int i) {
    return atn::Vector3(m[0][i], m[1][i], m[2][i]).Length_unk();
}

DrawEntry_unk::DrawEntry_unk(atn::LH_Model* model, Mtx* mtx, Mtx* nodes, int m18, DrawColor_unk* color,
                             DrawMaterials_unk* mats, DrawRemap_unk* remap, const atn::Sphere* sphere, int* m40,
                             unsigned int flags, atn::Scene* lens, int m98, const DrawCallback_unk* cb)
    : m00(-1), m04(flags), m08(model), m10(mtx), m14(nodes), m18(m18), m1C(color), m20(mats), m24(remap), m28(0),
      m30(*sphere), m40(m40), m44(0), m48(0), m4C(0), m50(0), m54(0), m58(0), m5C(0),
      m60(), m84(lens) {
    m88.mFunc1 = cb->mFunc1;
    m88.mFunc2 = cb->mFunc2;
    m88.mArg1 = cb->mArg1;
    m88.mArg2 = cb->mArg2;
    this->m98 = m98;
    m0C = (DrawModel_unk*)m08->fn_80475DF8();
    Mtx& m = *m10;
    float sz = ColLen_unk(m, 2);
    float sy = ColLen_unk(m, 1);
    float sx = ColLen_unk(m, 0);
    atn::Vector3 scale(sx, sy, sz);
    // inferred: MAX macro (the inner maximum is evaluated twice in the original)
    m2C = MAX(scale.x, MAX(scale.y, scale.z));
    if (m30.mRadius < 15.0f || (m04 & 4) == 4) {
        m28 = 1;
    }
    m60 = LightSet_unk::fn_8007A36C(lbl_8087EEF8, atn::Vector3(m30.mCenter), m30.mRadius, (int)m84);
}

void fn_8009E448(DrawEntry_unk* entry, DrawNode_unk* root) {
    int visible = 1;
    if ((((entry->m04 & 8) == 8 && lbl_8087EFA8->m104.mEnabled != 0) || lbl_8087EFA8->m13C != 0) &&
        lbl_8087EFA8->m150 != 0) {
        if ((&atn::RenderManager::instance_->mShadowCamera.mFrustum)->fn_8004FF58(&entry->m30) == 0) {
            visible = 0;
        }
    }
    for (unsigned int i = 0; i < entry->m54; i++) {
        DrawNode_unk* node = entry->m0C->m48[entry->m50[i]];
        int index = entry->m40 != 0 ? entry->m40[node->m18] : node->m18;
        if (entry->m44[index] == 0) {
            continue;
        }
        if (entry->m48 != 0 && !(node->m10[0] == 'o' && node->m10[1] == 'p' && node->m10[2] == '_')) {
            continue;
        }
        for (int j = 0; j < node->m70; j++) {
            fn_8009D58C(entry, node, &node->m74[j], visible);
        }
    }
}
