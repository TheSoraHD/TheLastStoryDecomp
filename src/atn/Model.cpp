// atn::Model / atn::ModelBase (0x800899DC-0x8009A5CC). Written in the order of the .dol; the
// functions not written yet are missing from this file (the unit is not linked).
#include "atn/MotionSlot_unk.h"
#include "atn/Texture_unk.h"
#include "atn/ModelPose_unk.h"
#include "atn/LH_Model.h"
#include "atn/Camera_unk.h"
#include "atn/GraphicsDevice.h"
#include "atn/Model_unk.h"
#include "atn/Material_unk.h"
#include "atn/LH_Motion.h"
#include "atn/ModelCamera_unk.h"
#include "atn/Csv.h"
#include "atn/Shader_unk.h"
#include "atn/MemoryManager.h"
#include "std/string.h"
#include "atn/AABB_unk.h"
#include "atn/PBone.h"
#include "atn/RenderManager.h"
#include "atn/Scene.h"
#include "atn/RenderSetting_unk.h"
#include "std/new.h"
#include <boost/bind.hpp>
#include "nw4r/math/triangular.h"
#include "atn/Light_unk.h"
#include "atn/DrawEntry_unk.h"
#include "atn/DrawHelper.h"
#include "atn/EulerToQuat_unk.h"
#include "math/VecAssign_unk.h"
#include "atn/TextureCompositor_unk.h"
#include "atn/AABBTransform_unk.h"

extern "C" char* strcpy(char* dst, const char* src);
extern "C" int strcmp(const char* a, const char* b);
extern "C" float fn_800DC288(const char* s); // inferred: atof
extern "C" int fn_800DC12C(const char* s);   // inferred: atoi
extern "C" int fn_8006AA20(const char* path); // inferred: the file exists
extern "C" std::string& fn_8006AD24(std::string& path, const std::string& ext); // inferred: changes the extension
extern "C" std::string fn_8006B174(const std::string& path); // inferred: file name of a path
std::string fn_8006B0C8(const std::string& path); // inferred: directory of a path
extern "C" atn::RenderConfig* lbl_8087EFA8; // inferred: render settings (frame speed at 0x3A4)
// inferred: base of the locked cache (scratch for the node matrices); name invented
#define LOCKED_CACHE_UNK ((atn::Matrix3x4*)0xE0000000)
extern "C" int sprintf(char* buf, const char* fmt, ...);
extern "C" int memcmp(const void* a, const void* b, unsigned long n);
extern "C" int rand();
extern "C" void PSMTXMultVecArray(const Mtx m, const atn::Vector3* srcBase, atn::Vector3* dstBase, unsigned int count);
extern "C" void PSMTXInverse(const Mtx src, Mtx inv);
extern "C" void PSMTXConcatArray(const Mtx a, const Mtx* srcBase, Mtx* dstBase, unsigned int count);
namespace atn { struct ModelBase; }
extern "C" void fn_8008BD10(atn::ModelBase* model); // inferred: creates the materials (a ModelBase member in the original)
extern "C" ShaderManager_unk* lbl_8087EFE0; // inferred: shader manager

// inferred: empty asserts of the release build (they keep fn_80091684 and fn_80095300 over the inline
// budget, as in the original); name invented
#define MTX_ASSERT_UNK(x) ((void)0)
// inferred: ten of them (about 400 are needed)
#define MTX_ASSERT10_UNK(x) \
    MTX_ASSERT_UNK(x); MTX_ASSERT_UNK(x); MTX_ASSERT_UNK(x); MTX_ASSERT_UNK(x); MTX_ASSERT_UNK(x); \
    MTX_ASSERT_UNK(x); MTX_ASSERT_UNK(x); MTX_ASSERT_UNK(x); MTX_ASSERT_UNK(x); MTX_ASSERT_UNK(x)

// inferred: b * a by value (weak copy 0x8008CD50); name invented
inline atn::Matrix3x4 MulMtx_unk(const atn::Matrix3x4& a, const atn::Matrix3x4& b) {
    MTX_ASSERT10_UNK(&a != 0); MTX_ASSERT10_UNK(&a != 0); MTX_ASSERT10_UNK(&a != 0); MTX_ASSERT10_UNK(&a != 0);
    MTX_ASSERT10_UNK(&a != 0); MTX_ASSERT10_UNK(&a != 0); MTX_ASSERT10_UNK(&a != 0); MTX_ASSERT10_UNK(&a != 0);
    MTX_ASSERT10_UNK(&a != 0); MTX_ASSERT10_UNK(&a != 0); MTX_ASSERT10_UNK(&a != 0); MTX_ASSERT10_UNK(&a != 0);
    MTX_ASSERT10_UNK(&a != 0); MTX_ASSERT10_UNK(&a != 0); MTX_ASSERT10_UNK(&a != 0); MTX_ASSERT10_UNK(&a != 0);
    MTX_ASSERT10_UNK(&a != 0); MTX_ASSERT10_UNK(&a != 0); MTX_ASSERT10_UNK(&a != 0); MTX_ASSERT10_UNK(&a != 0);
    MTX_ASSERT10_UNK(&a != 0); MTX_ASSERT10_UNK(&a != 0); MTX_ASSERT10_UNK(&a != 0); MTX_ASSERT10_UNK(&a != 0);
    MTX_ASSERT10_UNK(&a != 0); MTX_ASSERT10_UNK(&a != 0); MTX_ASSERT10_UNK(&a != 0); MTX_ASSERT10_UNK(&a != 0);
    MTX_ASSERT10_UNK(&a != 0); MTX_ASSERT10_UNK(&a != 0); MTX_ASSERT10_UNK(&a != 0); MTX_ASSERT10_UNK(&a != 0);
    MTX_ASSERT10_UNK(&a != 0); MTX_ASSERT10_UNK(&a != 0); MTX_ASSERT10_UNK(&a != 0); MTX_ASSERT10_UNK(&a != 0);
    MTX_ASSERT10_UNK(&a != 0); MTX_ASSERT10_UNK(&a != 0); MTX_ASSERT10_UNK(&a != 0); MTX_ASSERT10_UNK(&a != 0);
    atn::Matrix3x4 r;
    PSMTXConcat(b.m, a.m, r.m);
    return r;
}

extern "C" unsigned int fn_800DC6B4(const char* s); // inferred: string hash

// inferred: skin matrices of the weighted vertex blocks (the paired-single versions 0x8009A0F8/0x8009A2C0
// work on the locked cache; 0x80090C58/0x800910D4 on main memory and advance the output pointer)
extern "C" void C_QUATSlerp(const atn::Quaternion_unk* p, const atn::Quaternion_unk* q, atn::Quaternion_unk* r, float t);
extern "C" unsigned long LCLoadData(void* dst, void* src, unsigned long size);
extern "C" void LCQueueWait(unsigned long len);
extern "C" void fn_80099F74(const SkinWeight2_unk* w, const atn::Matrix3x4* mats, atn::Matrix3x4* out, int n);
extern "C" void fn_8009A018(const SkinWeight3_unk* w, const atn::Matrix3x4* mats, atn::Matrix3x4* out, int n);
extern "C" void fn_80098948(MotionPose_unk* out, unsigned int n, const MotionPose_unk* a, const MotionPose_unk* b, float t);
extern "C" void DCZeroRange(void* addr, unsigned long size);
extern "C" void fn_8009A490(Mtx* out, const Mtx* a, const Mtx* b, int n, const Mtx root);
extern "C" void fn_8009A504(Mtx* out, const Mtx* a, const Mtx* mats, const int* index, int n, const Mtx root);
extern "C" void fn_8009A0F8(atn::Matrix3x4* out, const atn::Matrix3x4* mats, const SkinWeight2_unk* w, int n);
extern "C" void fn_8009A2C0(atn::Matrix3x4** out, const atn::Matrix3x4* mats, const SkinWeight3_unk* w, int n);
extern "C" void fn_80090C58(atn::Matrix3x4** out, const atn::Matrix3x4* mats, const SkinWeight3_unk* w, int n);
extern "C" void fn_800910D4(atn::Matrix3x4** out, const atn::Matrix3x4* mats, const SkinWeight4_unk* w, int n);

#include "atn/MotionCmd_unk.h"
#include "atn/DebugMessages_unk.h"

// inferred: members of the global struct ModelJoint_unk, outside namespace atn (standard C++)
inline atn::Vector3 ModelJoint_unk::GetScale_unk() const {
    return m34;
}

inline atn::Vector3 ModelJoint_unk::GetRot_unk() const {
    return m40;
}

inline atn::Vector3 ModelJoint_unk::GetTrans_unk() const {
    return m4C;
}

namespace atn {

inline int RenderManager::GetPass_unk() const {
    return m2F8;
}

} // namespace atn


MaterialSet_unk::~MaterialSet_unk() {
    for (unsigned int i = 0; i < mMaterials.size(); i++) {
        delete mMaterials.mData[i];
    }
}

// inferred: releases the textures of every material (CharaManager::vf14 calls it on atn::Model::m104)
void MaterialSet_unk::fn_80089AD4() {
    for (unsigned int i = 0; i < mMaterials.mSize; i++) {
        for (int j = 0; j < mMaterials.mData[i]->m4A; j++) {
            if (mMaterials.mData[i]->m0C[j].mTexture != 0) {
                mMaterials.mData[i]->m0C[j].mTexture->fn_800D58A4();
            }
        }
    }
}

// inferred: the texture has an image or finished loading
static inline int IsTextureReady_unk(atn::Texture_unk* tex) {
    int ready = 0;
    if (tex->mImage != 0 || (((atn::Texture*)tex)->fn_800D59B8() == 0 && tex->m20.fn_80473EFC() == 3)) {
        ready = 1;
    }
    return ready;
}

// inferred: a texture of the materials is ready
int MaterialSet_unk::fn_80089B5C() {
    atn::Texture_unk* tex;
    for (unsigned int i = 0; i < mMaterials.mSize; i++) {
        for (int j = 0; j < mMaterials.mData[i]->m4A; j++) {
            tex = mMaterials.mData[i]->m0C[j].mTexture;
            if (tex != 0) {
                if (IsTextureReady_unk(tex)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

namespace atn {
// inferred: defined here, not inline in the class: the original emits them right after MaterialSet_unk
// (0x80089C28/0x80089CE4) and its 0.0f is the first float of .sdata2
ModelLod_unk::ModelLod_unk() : m08(0), m0C(0.0f) {}

ModelLod_unk::~ModelLod_unk() {
    mHandle.fn_80473F88();
}
} // namespace atn

// inferred: fills a node edit (flags: which parts are not identity); called by atn::Model::fn_80093F1C
extern "C" void fn_80089D70(atn::Model::NodeEdit_unk* edit, const char* name, const atn::Vector3& offset,
                            const atn::Vector3& rot, const atn::Vector3& scale, int flags) {
    edit->m00 = fn_800DC6B4(name);
    edit->m08 = offset;
    edit->m14 = rot;
    edit->m20 = scale;
    edit->m04 = flags;
    if (!((float)__fabs(offset.x) < 1.1920929e-7f && atn::Abs_unk(offset.y) < 1.1920929e-7f &&
          atn::Abs_unk(offset.z) < 1.1920929e-7f)) {
        edit->m04 |= 1;
    }
    if (!(atn::Abs_unk(rot.x) < 1.1920929e-7f && atn::Abs_unk(rot.y) < 1.1920929e-7f &&
          atn::Abs_unk(rot.z) < 1.1920929e-7f)) {
        edit->m04 |= 2;
    }
    if (!(atn::Abs_unk(scale.x - 1.0f) < 1.1920929e-7f && atn::Abs_unk(scale.y - 1.0f) < 1.1920929e-7f &&
          atn::Abs_unk(scale.z - 1.0f) < 1.1920929e-7f)) {
        edit->m04 |= 4;
    }
}

// inferred: reads a node edit from a "NODE_EDIT" line: node name, offset, rotation, scale and flags
extern "C" __declspec(noinline) void fn_80089EE4(atn::Model::NodeEdit_unk* edit, atn::CsvTab* csv) {
    char name[0x100];
    strcpy(name, csv->fn_8005B9CC());
    float x = fn_800DC288(csv->fn_8005B9CC());
    float y = fn_800DC288(csv->fn_8005B9CC());
    float z = fn_800DC288(csv->fn_8005B9CC());
    atn::Vector3 offset(x, y, z);
    x = fn_800DC288(csv->fn_8005B9CC());
    y = fn_800DC288(csv->fn_8005B9CC());
    z = fn_800DC288(csv->fn_8005B9CC());
    atn::Vector3 rot(x, y, z);
    x = fn_800DC288(csv->fn_8005B9CC());
    y = fn_800DC288(csv->fn_8005B9CC());
    z = fn_800DC288(csv->fn_8005B9CC());
    atn::Vector3 scale(x, y, z);
    fn_80089D70(edit, name, offset, rot, scale, fn_800DC12C(csv->fn_8005B9CC()));
}

// inferred: appends the node edits ("NODE_EDIT" lines) of a text file
extern "C" void fn_8008A00C(atn::SimpleVector<atn::Model::NodeEdit_unk>* edits, const void* text, int size) {
    atn::CsvTab csv(text, size);
    do {
        if (strcmp(csv.fn_8005B9CC(), "NODE_EDIT") == 0) {
            atn::Model::NodeEdit_unk edit;
            fn_80089EE4(&edit, &csv);
            edits->push_back(edit);
        }
    } while (csv.fn_8005BBF8() != 0);
}

namespace atn {

// inferred: pose buffer shared by every model (0x400 nodes of Model::Node_unk, allocated by the first model)
static Model::Node_unk* sNodePoses;

// inferred: allocates the pose buffer (name invented). A helper compiled here and inlined in Model::Model (the
// linker strips its unreferenced body): the weak constructor of Node_unk is emitted at 0x8008A4B0, right after
// fn_8008A00C, and its "" follows "NODE_EDIT" in the pool, as in the original (as a static function the "" came
// much later)
void NewNodePoses_unk() {
    if (sNodePoses == 0) {
        sNodePoses = new ((MemoryTag)6, "", "", 0) Model::Node_unk[0x400];
    }
}

// the bit fields in the init list fix the order of m20C and m210
ModelBase::ModelBase(unsigned int flags)
    : mFlags(flags), m54(1.0f), m58(0), m5C(0), m94(6), m98(0.0f), m134(0),
      m138(0), m14C(1.0f), m150(1.0f), m154(0.0f), m158(1.0f), m15C(0), m160(0), m1DC(0), m1E0(0), mCallback(),
      m208(0), m20C_31_24(0), m20C_23_16(1), m20C_15_8(0), m20C_7(0), mFlag6_unk(1), mFlag5_unk(0),
      mFlag4_unk(0), mFlag3_unk(0), mFlag2_unk(0), mFlag1_unk(0), m20C_0(0) {
    mSphere.mCenter.x = 0.0f;
    mSphere.mCenter.y = 0.0f;
    mSphere.mCenter.z = 0.0f;
    mSphere.mRadius = 0.0f;
    mAC = 1.0f;
    mB0 = -1;
    mB4 = -1;
}

ModelBase::~ModelBase() {
    fn_8008AA90();
}

// Compositor of a composite texture and its cache reference: atn/TextureCompositor_unk.h

// inferred: composite texture of a model (atn::ModelBase::m1E4); names invented
struct ModelComposite_unk {
    std::string mName;
    unsigned int m0C; // inferred: hash of the name
    ITextureCompositor* m10;
    CompositeCacheHandle_unk m14;
};

void ModelBase::fn_8008AA90() {
    m20C_31_24 = 0;
    for (unsigned int i = 0; i < m144.size(); i++) {
        m144[i]->m00--;
    }
    for (unsigned int i = 0; i < m13C.size(); i++) {
        delete m13C[i]->mLODs[0].mShader;
        delete m13C[i];
    }
    for (unsigned int i = 0; i < m1E4.mSize; i++) {
        if (m1E4[i]->m10 != 0) {
            delete m1E4[i]->m10;
            m1E4[i]->m10 = 0;
        }
        m1E4[i]->m14.Release_unk();
        delete m1E4[i];
    }
    if (m15C != 0) {
        delete m15C;
    }
    if (m160 != 0) {
        delete m160;
    }
    if (m58 != 0) {
        MemoryManager::Instance()->Free(m58);
        m58 = 0;
    }
}

// inferred: node index by name hash in the given LOD (inline of fn_800928B0). The model data is read again in each use, not kept in
// a local: fn_80093A1C shares its joint table with the search (0x80093A44)
inline const Model::Res_unk* LodResExpr_unk(const ModelBase* model, int lod) {
    return (const Model::Res_unk*)model->mLods[lod].m08;
}
inline int FindNode_unk(const ModelBase* model, unsigned int hash, int lod) {
    if (LodResExpr_unk(model, lod) == 0) {
        return -1;
    }
    for (int i = 0; i < LodResExpr_unk(model, lod)->m44; i++) {
        if (hash == LodResExpr_unk(model, lod)->m48[i]->m14) {
            return i;
        }
    }
    return -1;
}
// inferred: same search in the model data (fn_80098DD8)
inline int FindNodeRes_unk(const Model::Res_unk* res, unsigned int hash) {
    if (res == 0) {
        return -1;
    }
    for (int i = 0; i < res->m44; i++) {
        if (hash == res->m48[i]->m14) {
            return i;
        }
    }
    return -1;
}
inline int FindNodeIn_unk(const ModelBase* model, unsigned int hash, int lod) {
    return FindNodeRes_unk((const Model::Res_unk*)model->mLods[lod].m08, hash);
}
// inferred: model data of a LOD (name invented)
inline const Model::Res_unk* LodRes_unk(const ModelBase* model, int lod) {
    const Model::Res_unk* res = LodResExpr_unk(model, lod);
    return res;
}

// inferred: the material has a texture stage with the given id
inline bool HasStage_unk(Material_unk* m, int id) {
    return m->fn_80080528(id) != 0;
}

// inferred: loads the model, its materials ("material" next to the model, or `node`) and sets the
// draw priority from the hash of the file name
void ModelBase::fn_8008AD4C(const char* path, const char* node) {
    m20C_31_24 = 1;
    mLods[0].mHandle.vf0C(path);
    std::string mat;
    if (node == 0) {
        mat = path;
        mat = fn_8006AD24(mat, std::string("material"));
    } else {
        mat = node;
    }
    if (fn_8006AA20(mat.c_str())) {
        mFC.vf0C(mat.c_str());
    }
    unsigned int lo = fn_800DC6B4(fn_8006B174(std::string(path)).c_str());
    unsigned int hi = fn_800DC6B4(fn_8006B174(std::string(path)).c_str());
    m98 = 1e-5f * (float)((lo & 0xFF) | (hi & 0xFF00));
}

const char* ModelBase::fn_8008B130() {
    return mLods[0].mHandle.fn_80473F18();
}

unsigned int ModelBase::fn_8008B138() {
    return mLods[0].mHandle.fn_80473F34();
}

// inferred: binds the textures of the materials from the directory of the model (name invented)
inline void BindTextures_unk(ModelBase* self) {
    std::string dir = fn_8006B0C8(std::string(self->fn_8008B130()));
    for (unsigned int i = 0; i < self->m104.mMaterials.size(); i++) {
        TexGetter_unk getter = boost::bind(&ModelBase::fn_80095B08, self, _1);
        self->m104.mMaterials.mData[i]->fn_80080C20(dir, getter);
    }
}

// inferred: some texture of the materials is still loading (name invented)
inline int TexLoading_unk(ModelBase* m) {
    int loading = 0;
    for (unsigned int i = 0; i < m->m104.mMaterials.size(); i++) {
        for (int j = 0; j < m->m104.mMaterials.mData[i]->m4A; j++) {
            Texture_unk* tex = m->m104.mMaterials.mData[i]->m0C[j].mTexture;
            if (tex != 0 && ((atn::Texture*)tex)->fn_800D59B8()) {
                loading = 1;
            }
        }
    }
    return loading;
}
// inferred: fn_80081BD0 of every material (name invented)
inline void InitMats_unk(ModelBase* m) {
    for (unsigned int i = 0; i < m->m104.mMaterials.size(); i++) {
        m->m104.mMaterials.mData[i]->fn_80081BD0();
    }
}
// inferred: load state machine (m20C_31_24); returns nonzero while the model is still loading
int ModelBase::fn_8008B140() {
    switch (m20C_31_24) {
    case 1:
        if (mLods[0].mHandle.fn_80473F50()) {
            return 1;
        }
        if (mLods[0].mHandle.fn_80473EFC() == 3) {
            m20C_31_24 = 5;
        } else {
            m20C_31_24 = 9;
            break;
        }
    case 5: {
        int i;
        int busy;
        ModelLod_unk* lod;
        for (lod = &mLods[1], busy = 0, i = 1; i < m20C_23_16; lod++, i++) {
            if (lod->mHandle.fn_80473F50()) {
                busy = 1;
            }
        }
        if (mFlag5_unk) {
            int shadow = m1C4.mHandle.fn_80473F50();
            busy = busy || shadow;
            if (!shadow && m1C4.mHandle.fn_80473EFC() == 4) {
                mFlag5_unk = 0;
            }
        }
        if (busy) {
            return 1;
        }
        fn_8009303C();
        if (mFlag1_unk) {
            for (int i = 1; i < m20C_23_16; i++) {
                fn_8008C62C(i);
            }
            m20C_31_24 = 8;
            mFlag1_unk = 0;
            break;
        }
        fn_8008C950();
        int done = 1;
        int plain = 1;
        if ((mFlags & 2) != 2 && mLods[0].mHandle.fn_80476194() == 0) {
            plain = 0;
        }
        if (!plain && mLods[0].mHandle.fn_804761B0() == 0) {
            done = 0;
        }
        if (done) {
            Res_unk* res = GetRes_unk();
            if (res != 0 && res->m38->m10 != 1) {
                char msg[0x100];
                sprintf(msg, "WARNING Occlusion '%s' was build with motion\n", mLods[0].mHandle.fn_80473F18());
                msg[0xFF] = 0;
                lbl_8087EEB8->fn_800697D8(msg);
            }
            m20C_31_24 = 8;
            break;
        }
        m20C_31_24 = 2;
    }
    case 2:
        if (m1E4.mSize != 0) {
            int busy = 0;
            for (unsigned int i = 0; i < m1E4.mSize; i++) {
                ITextureCompositor* tex = m1E4[i]->m10;
                if (tex != 0 && tex->vf0C()) {
                    busy = 1;
                }
            }
            if (busy || fn_8008B964()->mPassHeads[1] != 0) {
                return 1;
            }
            for (unsigned int i = 0; i < m1E4.mSize; i++) {
                ITextureCompositor* tex = m1E4[i]->m10;
                if (tex != 0) {
                    if (tex->m08 == 0) {
                        tex->vf14();
                        return 1;
                    }
                    if (!tex->vf10()) {
                        return 1;
                    }
                    if (m1E4[i]->m10 != 0) {
                        delete m1E4[i]->m10;
                        m1E4[i]->m10 = 0;
                    }
                }
            }
        }
        m20C_31_24 = 3;
    case 3:
        if (m1E4.mSize != 0) {
            int ready = 1;
            for (unsigned int i = 0; i < m1E4.mSize; i++) {
                ITextureCompositor* tex = m1E4[i]->m10;
                if (tex != 0 && !tex->vf10()) {
                    ready = 0;
                }
            }
            if (!ready) {
                return 1;
            }
            for (unsigned int i = 0; i < m1E4.mSize; i++) {
                if (m1E4[i]->m10 != 0) {
                    delete m1E4[i]->m10;
                }
                m1E4[i]->m10 = 0;
            }
        }
        m20C_31_24 = 7;
    case 7:
        if (mFC.fn_80473F50()) {
            return 1;
        }
        fn_8008BD10(this);
        GetModel_unk()->fn_8008C850(&m104);
        if (!mFlag3_unk) {
            BindTextures_unk(this);
        }
        m20C_31_24 = 4;
    case 4: {
        int loading = TexLoading_unk(this);
        if (loading) {
            return 1;
        }
        InitMats_unk(this);
        if (mFlag2_unk) {
            mFlag2_unk = 0;
            m20C_31_24 = 8;
        } else {
            m20C_31_24 = 6;
        }
    }
    case 6:
        if (vf20()) {
            return 1;
        }
        m20C_31_24 = 8;
        vf24();
        break;
    }
    return 0;
}
} // namespace atn


namespace atn {

int ModelBase::vf20() {
    return 0;
}

void ModelBase::vf24() {
}

// inferred: the binding loop is an inline (its stack is in the reverse order of the function's own temporaries)
void ModelBase::fn_8008B978(int unbound) {
    mFlag3_unk = unbound;
    if (!mFlag3_unk) {
        BindTextures_unk(this);
        m20C_31_24 = 4;
        mFlag2_unk = 1;
    }
}

// inferred: loaded material `i` of the material file (LoadMaterial::mMaterials)
inline Material_unk* LoadedMaterial_unk(LH_Material& file, int i) {
    return (*(std::vector<Material_unk*>*)file.fn_80474860())[i];
}

// inferred: debug menu folder of the model (created on first use when the debug menu is on)
inline atn::MindowsFolder* ModelFolder_unk(ResHandle& handle, const char* name) {
    atn::MindowsFolder* parent = lbl_8087EFA8->m04C; // inferred: debug menu folder of the models
    if (handle.mRes == 0 && parent != 0 && lbl_8087EF10 != 0) {
        return handle.mRes = parent->fn_8008937C(name);
    }
    return 0;
}

} // namespace atn

// inferred: path of the model file (name invented)
static inline const char* ModelPath_unk(atn::ModelBase* model) {
    return model->mLods[0].mHandle.fn_80473F18();
}

// inferred: creates the materials and binds their shaders after the material file is loaded. A member of
// ModelBase in the original (declared here until Model_unk.h is changed in a batch re-pairing).
extern "C" void fn_8008BD10(atn::ModelBase* model) {
    using namespace atn;
    int count = model->GetRes_unk()->m30;
    if (count > 0xFE) {
        char msg[0x100];
        sprintf(msg, "WARNING Too many materials (%d) in '%s'\n", count, model->mLods[0].mHandle.fn_80473F18());
        msg[0xFF] = 0;
        lbl_8087EEB8->fn_800697D8(msg);
    }
    model->m144.Resize_unk(count, 6);
    model->m104.mMaterials.Resize_unk(count, 6);
    if ((model->mFlags & 0x800000) == 0x800000) {
        model->mF4.Resize_unk(count, 6);
    }
    for (int i = 0; i < count; i++) {
        model->m144[i] = 0;
        model->m104.mMaterials[i] = 0;
        if (model->mF4.mSize != 0) {
            model->mF4[i] = 1;
        }
    }
    if (model->mFC.fn_80473EFC() == 3) {
        if ((int)model->mFC.fn_8047486C() > 0xFE) {
            char msg[0x100];
            sprintf(msg, "WARNING Too many materials (%d) in '%s'\n", model->mFC.fn_8047486C(), model->mFC.fn_80473F18());
            msg[0xFF] = 0;
            lbl_8087EEB8->fn_800697D8(msg);
        }
        if (model->mLods[0].mHandle.fn_80476204() == 0) {
            for (int i = 0; i < (int)model->mFC.fn_8047486C(); i++) {
                Material_unk* m = LoadedMaterial_unk(model->mFC, i);
                unsigned char* flags = (unsigned char*)&m->m4E; // inferred: four tristate flags (1 = model default)
                for (int k = 0; k < 4; k++) {
                    if ((int)flags[k] == 1) {
                        flags[k] = 0;
                    }
                }
            }
        }
        for (int i = 0; i < count; i++) {
            Material_unk* found = 0;
            const char* name = model->GetRes_unk()->m50[i];
            unsigned int hash = fn_800DC6B4(name);
            for (int j = 0; j < (int)model->mFC.fn_8047486C(); j++) {
                if (hash == LoadedMaterial_unk(model->mFC, j)->m00) {
                    found = LoadedMaterial_unk(model->mFC, j);
                    break;
                }
            }
            ShaderLOD_unk* lod;
            if (found == 0) {
                char msg[0x100];
                sprintf(msg, "WARNING Material '%s' was not matched in model '%s'\n", name, model->mLods[0].mHandle.fn_80473F18());
                msg[0xFF] = 0;
                lbl_8087EEB8->fn_800697D8(msg);
                lod = lbl_8087EFE0->fn_800C5F5C("error_unmatched_material");
            } else {
                lod = lbl_8087EFE0->fn_800C5FF0(found->m04);
            }
            if (lod == 0) {
                char msg[0x100];
                sprintf(msg, "WARNING Shader was not found for model '%s'\n", model->mLods[0].mHandle.fn_80473F18());
                msg[0xFF] = 0;
                lbl_8087EEB8->fn_800697D8(msg);
                lod = lbl_8087EFE0->fn_800C5F5C("error_missing_shader");
            }
            model->m144[i] = lod;
            lod->m00++;
            if (found != 0) {
                model->m104.mMaterials[i] = new ((MemoryTag)6, "", "", 0) Material_unk(lod->mLODs[0].mShader);
                model->m104.mMaterials[i]->fn_80080584(*found);
            } else {
                model->m104.mMaterials[i] = new ((MemoryTag)6, "", "", 0) Material_unk(lod->mLODs[0].mShader);
                model->m104.mMaterials[i]->fn_80080B34(lod->mLODs[0].mShader->mDesc);
            }
        }
    } else {
        char msg[0x100];
        sprintf(msg, "WARNING no material file found: '%s'\n", model->mLods[0].mHandle.fn_80473F18());
        msg[0xFF] = 0;
        lbl_8087EEB8->fn_800697D8(msg);
        ModelLod_unk* main = &model->mLods[0];
        model->m13C.Resize_unk(((ModelBase::Res_unk*)main->m08)->m30, 6);
        if (((ModelBase::Res_unk*)main->m08)->m34 != 0) {
            for (int i = 0; i < ((ModelBase::Res_unk*)main->m08)->m30; i++) {
                ShaderTex_unk* tex = new ((MemoryTag)6, "", "", 0) ShaderTex_unk(main, ((ModelBase::Res_unk*)main->m08)->m34[i]);
                ShaderLOD_unk* lod = new ((MemoryTag)6, "", "", 0) ShaderLOD_unk();
                lod->fn_800C4ECC(tex, 0.0f);
                model->m13C[i] = lod;
                model->m144[i] = lod;
                lod->m00++;
                lod->fn_800C4F38(&model->m104.mMaterials[i]);
                model->m104.mMaterials[i]->fn_80080B34(model->GetRes_unk()->m34[i]);
            }
        } else {
            ShaderLOD_unk* lod = lbl_8087EFE0->fn_800C5F5C("error_missing_material");
            for (int i = 0; i < ((ModelBase::Res_unk*)main->m08)->m30; i++) {
                lod->m00++;
                lod->fn_800C4F38(&model->m104.mMaterials[i]);
            }
        }
    }
    model->m104.m08[0].Resize_unk(count, 6, "");
    model->m104.m28.Resize_unk(count, 6, "");
    for (unsigned int i = 0; i < model->m104.mMaterials.size(); i++) {
        model->m104.m08[0][i] = i;
        model->m104.m28[i] = model->m104.mMaterials[i]->fn_800804D0(0xB);
        if (model->m104.mMaterials[i]->m4B != 0) {
            model->m20C_0 = 1;
        }
    }
    for (int i = 1; i < model->m20C_23_16; i++) {
        model->fn_8008C62C(i);
    }
    if ((model->mFlags & 0x200) == 0x200) {
        atn::MindowsFolder* folder = ModelFolder_unk(model->m210, fn_8006B174(std::string(ModelPath_unk(model))).c_str());
        for (unsigned int i = 0; i < model->m104.mMaterials.size(); i++) {
            const char* matched = 0;
            if (model->mFC.fn_80473EFC() == 3) {
                const char* name = model->GetRes_unk()->m50[i];
                unsigned int hash = fn_800DC6B4(name);
                for (int j = 0; j < (int)model->mFC.fn_8047486C(); j++) {
                    if (hash == LoadedMaterial_unk(model->mFC, j)->m00) {
                        matched = name;
                        break;
                    }
                }
            }
            model->m104.mMaterials[i]->fn_800816B4(folder, matched);
        }
    }
}

namespace atn {

void ModelBase::fn_8008C62C(int lod) {
    Res_unk* main = (Res_unk*)mLods[0].m08;
    ModelLod_unk* l = &mLods[lod];
    int n = ((Res_unk*)l->m08)->m30;
    m104.m08[lod].Resize_unk(main->m30, 6, 0);
    for (int i = 0; i < n; i++) {
        const char* name = ((Res_unk*)l->m08)->m50[i];
        unsigned int hash = fn_800DC6B4(name);
        int index = -1;
        for (unsigned int j = 0; j < m104.mMaterials.mSize; j++) {
            if (hash == m104.mMaterials[j]->m00) {
                index = j;
                break;
            }
        }
        if (index < 0) {
            char msg[0x100];
            sprintf(msg, "Lod \"%s\" material \"%s\" not matched\n",
                    fn_8006B174(std::string(l->mHandle.fn_80473F18())).c_str(), name);
            msg[0xFF] = 0;
            lbl_8087EEB8->fn_800697D8(msg);
            index = -4;
        }
        m104.m08[lod][i] = index;
    }
}

void Model::fn_8008C828(MaterialSet_unk* list) {
    if (list == m138) {
        return;
    }
    m138 = list;
    if (list != 0) {
        fn_8008C850(list);
    } else {
        fn_8008C850(&m104);
    }
}

void Model::fn_8008C850(MaterialSet_unk* list) {
    mFlags &= ~0x2000;
    mFlags &= ~0x40000;
    mFlags &= ~0x30;
    mFlags &= ~0x20000;
    for (unsigned int i = 0; i < list->mMaterials.mSize; i++) {
        Material_unk* m = list->mMaterials.mData[i];
        if (m->fn_800816A8()) {
            mFlags |= 0x10;
        } else {
            mFlags |= 0x20;
        }
        if (HasStage_unk(m, 0x15)) {
            mFlags |= 0x2000;
        }
        if (HasStage_unk(m, 0x14)) {
            mFlags |= 0x40000;
        }
        if (m->m48 & 2) {
            mFlags |= 0x20000;
        }
    }
}

// inferred: size of a box: the differences go through locals (y first); name invented
static inline atn::Vector3 BoxSize_unk(const atn::Vector3& max, const atn::Vector3& min) {
    float y = max.y - min.y;
    float x = max.x - min.x;
    float z = max.z - min.z;
    return atn::Vector3(x, y, z);
}

void ModelBase::fn_8008C950() {
    ModelLod_unk* lod = &mLods[0];
    Res_unk* res = (Res_unk*)lod->m08;
    if (res == 0) {
        return;
    }
    mMtx.mNodes.Resize_unk(res->m44, 6);
    if (((Res_unk*)lod->m08)->m44 * 0x30 > 0x1800) {
        char msg[0x100];
        sprintf(msg, "Model %s: too many nodes (%d, max %d)", fn_8008B130(), ((Res_unk*)lod->m08)->m44, 0x80);
        lbl_8087EEB8->fn_800697D8(msg);
    }
    unsigned int size = (((Res_unk*)lod->m08)->m38->m10 * 0x30 + 0x1F) & ~0x1F;
    m58 = MemoryManager::Instance()->fn_800838B8(size, 0x20, (MemoryTag)9, "", "", 0);
    mE4.Resize_unk(((Res_unk*)lod->m08)->m44, 6);
    mEC.Resize_unk(((Res_unk*)lod->m08)->m44, 6);
    for (int i = 0; i < ((Res_unk*)lod->m08)->m44; i++) {
        mE4[i] = -1;
        mEC[i] = 1;
    }
    m90 = lod->mHandle.fn_80476130();
    res = (Res_unk*)lod->m08;
    mSphere.mCenter = (res->GetMax_unk() + res->GetMin_unk()) * 0.5f;
    mSphere.mRadius = BoxSize_unk(res->GetMax_unk(), res->GetMin_unk()).Length_unk() * 0.5f;
    CalcMatrixStack(0, ModelNodeCallback_unk());
}


// inferred: the occlusion data of the model needs no test (flag 2, no occlusion data, or ready), as in
// fn_8008CD60; name invented
static inline bool IsReady_unk(ModelBase* model) {
    bool noOcclusion;
    bool ready;
    ready = true;
    noOcclusion = true;
    if ((model->mFlags & 2) != 2 && model->mLods[0].mHandle.fn_80476194() == 0) {
        noOcclusion = false;
    }
    if (!noOcclusion && model->mLods[0].mHandle.fn_804761B0() == 0) {
        ready = false;
    }
    return ready;
}

// inferred: flag tests of mFlags (names invented)
static inline bool HasFlag_unk(ModelBase* model, unsigned int flag) {
    return (model->mFlags & flag) == flag;
}

// inferred: flag tests of mFlags and the scene of the model (the current one by default) as inline expressions
// (names invented)
static inline int TestFlags_unk(unsigned int flags, unsigned int flag) {
    return (flags & flag) == flag;
}

static inline int IsMirrored_unk(unsigned int flags) {
    return TestFlags_unk(flags, 0x400) || TestFlags_unk(flags, 0x800);
}

static inline Scene* CurrentScene_unk() {
    return RenderManager::instance_->mScene;
}

static inline Scene* SceneOr_unk(Scene* scene) {
    return scene == 0 ? CurrentScene_unk() : scene;
}

static inline int SceneReflects_unk(ModelBase* model) {
    return SceneOr_unk(model->m1DC)->mReflectChara != 0 || (model->mFlags & 0x1000) == 0x1000;
}

// inferred: the model is drawn in the reflection pass (flags 0x400 or 0x800, and the scene reflects the
// characters or flag 0x1000), as in fn_8008CD60; name invented
static inline int IsReflected_unk(ModelBase* model) {
    return IsMirrored_unk(model->mFlags) && SceneReflects_unk(model);
}

// inferred: queues the model in the render passes of its flags (only the occlusion pass while its occlusion
// data is pending); updates the scene of the bounding sphere and draws the debug joints and sphere
static inline bool LacksFlag_unk(const ModelBase* model, unsigned int flag) {
    return !((model->mFlags & flag) == flag);
}

static inline unsigned int FlagsOf_unk(const ModelBase* model) {
    return model->mFlags;
}

static inline MtxPtr NodeMtx_unk(const ModelBase* model, int index) {
    return (index < 0) ? 0 : model->mMtx.mNodes[index].m;
}

static inline Vector3 TransOf_unk(const Mtx m) {
    return Vector3(m[0][3], m[1][3], m[2][3]);
}

// inferred: the occlusion and reflection conditions are the inlines IsReady_unk and IsReflected_unk, shared with
// fn_8008D78C; the reflection test is written as expressions (registers of its temporaries)
void Model::fn_8008CD60() {
    if (mLods[0].mHandle.fn_804761B0()) {
        RenderManager::instance_->AddRender(this, 0, m98);
        return;
    }
    if (mLods[0].m08 == 0) {
        return;
    }
    RenderManager::instance_->AddRender(this, 2, 0.0f);
    if (LacksFlag_unk(this, 0x10000)) {
        m1DC = RenderManager::instance_->fn_800C122C(fn_80094F98());
    }
    if (HasFlag_unk(this, 0x400000)) {
        RenderManager::instance_->AddRender(this, 0x10, m98);
        return;
    }
    if (IsReady_unk(this)) {
        RenderManager::instance_->AddRender(this, 0, m98);
    } else if (lbl_8087EFA8->m014 == 0) {
        if ((mFlags & 4) == 4) {
            RenderManager::instance_->AddRender(this, 3, m98);
        }
        if (IsReflected_unk(this)) {
            RenderManager::instance_->AddRender(this, 4, m98);
        }
        if ((FlagsOf_unk(this) & 0x1000000) != 0x1000000 && (mFlags & 0x10) == 0x10) {
            RenderManager::instance_->AddRender(this, 8, m98);
        }
        if ((FlagsOf_unk(this) & 0x1000000) != 0x1000000 && (mFlags & 0x20) == 0x20) {
            RenderManager::instance_->AddRender(this, 6, m98);
        }
        if ((mFlags & 0x4000) == 0x4000) {
            RenderManager::instance_->AddRender(this, 10, m98);
            RenderManager::instance_->AddRender(this, 5, m98);
        }
        if ((mFlags & 0x2000) == 0x2000) {
            RenderManager::instance_->AddRender(this, 9, m98);
        }
    }
    if (lbl_8087EFA8->m00C != 0) {
        for (int i = 0; i < GetRes_unk()->m44; i++) {
            MtxPtr m = NodeMtx_unk(this, i);
            NodeRes_unk* joint = GetRes_unk()->m48[i];
            lbl_8087EEB0->fn_80063D3C(TransOf_unk(m), 0.5f, m98, 0xFFFFFFFF);
            if (joint->m1C >= 0) {
                MtxPtr p = NodeMtx_unk(this, joint->m1C);
                lbl_8087EEB0->fn_80063764(TransOf_unk(p), TransOf_unk(m), m98,
                                          0xFFFFFFFF);
            }
        }
    }
    if (lbl_8087EFA8->m010 != 0) {
        Sphere sphere = fn_80094F98();
        lbl_8087EEB0->fn_80063D3C(sphere.mCenter, sphere.mRadius, m98, 0xFFFFFFFF);
    }
}

void ModelBase::vf18(RenderManager* view) {
    if (m20C_31_24 == 8) {
        fn_8008D78C(view);
        if (mFlag6_unk) {
            fn_80091684(view->mCamera.mView.m, mLods[mMtx.m48].m10.mData);
        }
        if (m20C_0) {
            fn_80095CD0();
        }
    }
}

// inferred: element-wise matrix sum and scale (the arguments of the constructor are evaluated from
// the last one); names invented
static inline Matrix3x4 MtxAdd_unk(const Matrix3x4& a, const Matrix3x4& b) {
    return Matrix3x4(a.m[0][0] + b.m[0][0], a.m[0][1] + b.m[0][1], a.m[0][2] + b.m[0][2], a.m[0][3] + b.m[0][3],
                     a.m[1][0] + b.m[1][0], a.m[1][1] + b.m[1][1], a.m[1][2] + b.m[1][2], a.m[1][3] + b.m[1][3],
                     a.m[2][0] + b.m[2][0], a.m[2][1] + b.m[2][1], a.m[2][2] + b.m[2][2], a.m[2][3] + b.m[2][3]);
}
static inline Matrix3x4 MtxScale_unk(const Matrix3x4& a, float s) {
    return Matrix3x4(a.m[0][0] * s, a.m[0][1] * s, a.m[0][2] * s, a.m[0][3] * s, a.m[1][0] * s, a.m[1][1] * s,
                     a.m[1][2] * s, a.m[1][3] * s, a.m[2][0] * s, a.m[2][1] * s, a.m[2][2] * s, a.m[2][3] * s);
}

// inferred: point through a matrix, by value (name invented)
static inline Vector3 MulPoint_unk(const Matrix3x4& m, const Vector3& v) {
    Vector3 r = v;
    PSMTXMultVec(m.m, &r, &r);
    return r;
}

// inferred: distance between two points (name invented)
static inline float Distance_unk(const Vector3& a, const Vector3& b) {
    return (a - b).Length_unk();
}

// inferred: bounding sphere of the shadow model m1C4 (its box, not scaled) in world space, with the matrix of
// fn_80094F98 (expanded by the original in vf14); name invented
static inline Sphere ShadowSphere_unk(ModelBase* model) {
    ModelBase::Res_unk* res = (ModelBase::Res_unk*)model->m1C4.m08;
    Sphere sphere;
    sphere.mCenter = (res->GetMax_unk() + res->GetMin_unk()) * 0.5f;
    sphere.mRadius = 0.5f * (res->GetMax_unk() - res->GetMin_unk()).Length_unk();
    Matrix3x4 mtx = model->mMtx;
    if (model->mB0 >= 0) {
        if (model->mB4 >= 0) {
            mtx = MtxScale_unk(MtxAdd_unk(model->mMtx.mNodes[model->mB0], model->mMtx.mNodes[model->mB4]),
                               0.5f);
        } else {
            mtx = model->mMtx.mNodes.mData[model->mB0];
        }
    }
    sphere.mCenter = MulPoint_unk(mtx, sphere.mCenter);
    return sphere;
}

// inferred: visibility result of the entry of a map tree (visible when the entry is not set); name invented
static inline int IsVisible_unk(const AABBTree::Handle& handle) {
    int valid = 0;
    if (handle.mTree != 0 && handle.mNode != 0) {
        valid = 1;
    }
    if (valid) {
        const AABBTree::Node* node = handle.mNode;
        return handle.mTree->mVisible.mData[node->mIndex];
    }
    return 1;
}

// inferred: flags not set, over the word and over the model (names invented)
static inline bool LacksFlag_unk(const unsigned int& flags, unsigned int flag) {
    return (flags & flag) != flag;
}
static inline bool LacksFlag_unk(ModelBase* model, unsigned int flag) {
    return !HasFlag_unk(model, flag);
}

static inline float Square_unk(float x) {
    return x * x;
}

// inferred: visibility of the model for the view (called by vf18; mFlag6_unk is what vf10 and fn_8008E818 draw
// by): the result of its entry in the map tree (m200), then the frustum test of its bounding sphere (or of the
// shadow model), the occlusion test or the distance / screen size culling, the reflection pass, and the flags
// 0x40000 (asks for the screen copy) and 0x400000 (always visible)
void ModelBase::fn_8008D78C(RenderManager* view) {
    Sphere sphere = GetModel_unk()->fn_80094F98();
    mFlag6_unk = IsVisible_unk(m200);
    if (mFlag6_unk && !view->mCamera.mFrustum.fn_8004FF58(&sphere)) {
        mFlag6_unk = 0;
        if (mFlag5_unk && mFlag4_unk) {
            Sphere shadow = ShadowSphere_unk(this);
            if (view->mCamera.mFrustum.fn_8004FF58(&shadow)) {
                mFlag6_unk = 1;
            }
        }
    }
    if (mFlag6_unk && !IsReady_unk(this)) {
        if (lbl_8087EFA8->m1D0 != 0 && view->m2F8 != 0 && LacksFlag_unk(mFlags, 0x2000000)) {
            AABB_unk box;
            if (LacksFlag_unk(this, 1)) {
                const float& r = sphere.mRadius;
                VecAssign_unk(box.mMin, sphere.mCenter - Vector3(r, r, r));
                box.mMax = sphere.mCenter + Vector3(r, r, r);
            } else {
                box = GetModel_unk()->fn_80095300();
            }
            mFlag6_unk = RenderManager::instance_->fn_800C0A50(&box);
        }
    } else if (mFlag6_unk && IsReady_unk(this)) {
        if (Distance_unk(view->mCamera.mPos, sphere.mCenter) - sphere.mRadius > lbl_8087EFA8->m1EC) {
            mFlag6_unk = 0;
        } else {
            AABB_unk screen;
            screen.fn_8006FEBC(&GetModel_unk()->fn_80095300());
            float w = screen.mMax.x - screen.mMin.x;
            if (w * (screen.mMax.y - screen.mMin.y) < Square_unk(lbl_8087EFA8->m1F0)) {
                mFlag6_unk = 0;
            }
        }
    }
    if (!mFlag6_unk) {
        if (IsReflected_unk(this) && HasFlag_unk(this, 0x400)) {
            Scene* scene = m1DC;
            if (scene == 0) {
                scene = RenderManager::instance_->mScene;
            }
            Sphere mirrored;
            mirrored.mCenter = MulPoint_unk(scene->mReflect, sphere.mCenter);
            mirrored.mRadius = sphere.mRadius;
            if (view->mCamera.mFrustum.fn_8004FF58(&mirrored)) {
                mFlag6_unk = 1;
            }
        }
    }
    if (mFlag6_unk && (mFlags & 0x40000) == 0x40000) {
        view->m54960 = 1;
    }
    if ((mFlags & 0x400000) == 0x400000) {
        mFlag6_unk = 1;
    }
}

// inferred: the bounding sphere is computed and dropped (as in the original; name invented)
static inline void CalcSphere_unk(ModelBase* model) {
    model->GetModel_unk()->fn_80094F98();
}

// inferred: reflection matrix of the scene of the model (name invented)
static inline const Matrix3x4& ReflectOf_unk(ModelBase* model) {
    return SceneOr_unk(model->m1DC)->mReflect;
}

// inferred: view matrix of the camera (through the reflection matrix of the scene for the mirrored models in the
// reflection pass) and update of the skinning matrices with it; name invented
static inline void UpdateView_unk(ModelBase* model, RenderManager* view) {
    Matrix3x4 mtx = view->mCamera.mView;
    if ((model->mFlags & 0x400) == 0x400 && view->GetPass_unk() == 4) {
        mtx = MulMtx_unk(ReflectOf_unk(model), mtx);
    }
    if (view->GetPass_unk() != 10) {
        model->fn_80091A90(mtx.m);
    }
}

// inferred: draw: picks the level of detail (with the LOD bias of the render settings in the shadow and
// reflection passes), updates the skinning matrices for the view and draws (fn_8008E818)
void ModelBase::vf10(RenderManager* view) {
    if (m20C_31_24 == 8 && mFlag6_unk) {
        int lod = mMtx.m48;
        CalcSphere_unk(this);
        if (view->GetPass_unk() == 3 || view->GetPass_unk() == 4) {
            int bias = lbl_8087EFA8->m178;
            mMtx.m48 += bias;
            if (mMtx.m48 >= m20C_23_16) {
                mMtx.m48 = m20C_23_16 - 1;
            }
        }
        UpdateView_unk(this, view);
        fn_8008E818(view);
        const int* remap = mLods[mMtx.m48].m10.mData;
        if (view->GetPass_unk() == 10) {
            CalcMatrixStack(0, ModelNodeCallback_unk());
            fn_80091684(view->mCamera.mView.m, remap);
        }
        mMtx.m48 = lod;
    }
}
} // namespace atn

namespace atn {
struct GraphicsDevice_unk;
}
extern "C" atn::GraphicsDevice_unk* lbl_8087EEE0; // inferred: graphics device (include/atn/GraphicsDevice.h)

// inferred: blinking of the materials of m15C in the pass 10 (value in [0, 1] moved by sBlinkStep in the
// direction sBlinkDir); names invented
static float sBlinkStep_unk = 0.01f;
static float sBlinkDir_unk = 1.0f;

// inferred: value clamped to [lo, hi], by reference (the two bounds are constant temporaries in .sdata); name
// invented
static inline float ClampRef_unk(float v, const float& lo, const float& hi) {
    return (v < lo) ? lo : ((v > hi) ? hi : v);
}

// inferred: colour from four floats in [0, 1] (name invented)
static inline GXColor ToGXColor_unk(const atn::Color& color) {
    GXColor c;
    c.r = (unsigned char)(255.0f * color.r);
    c.g = (unsigned char)(255.0f * color.g);
    c.b = (unsigned char)(255.0f * color.b);
    c.a = (unsigned char)(255.0f * color.a);
    return c;
}
static inline void SetMatColor_unk(Material_unk* material, const GXColor& color) {
    material->mColor = color;
}

// inferred: node and "op_" visibility of a draw state (name invented)
static inline void SetNodeShow_unk(DrawEntry_unk& entry, unsigned char* show, int opaque) {
    entry.m44 = show;
    entry.m48 = opaque;
}

// inferred: nodes to draw of a draw state (name invented)
static inline void SetDrawNodes_unk(DrawEntry_unk& entry, short* nodes, unsigned int count) {
    entry.m50 = nodes;
    entry.m54 = count;
}

// inferred: draws the meshes of the model: level of detail (the shadow model in the shadow pass), materials
// of the pass, world matrix and bounding sphere, then the draw state DrawEntry_unk (atn/ModelDraw_unk.cpp)
namespace atn {
void ModelBase::fn_8008E818(RenderManager* view) {
    static float sBlink_unk; // inferred: static of the function (its store is not ordered with the others, 0x8008E984)
    int* remap;
    ModelBase::Mtx_unk* mtx = GetMtx_unk();
    ModelLod_unk* lod = &mLods[mtx->m48];
    if (mFlag5_unk && mFlag4_unk && fn_8008B964()->GetPass_unk() == 3) {
        lod = &m1C4;
    }
    remap = lod->m10.mData;
    if (view->GetPass_unk() == 10) {
        float v = sBlinkStep_unk * sBlinkDir_unk + sBlink_unk;
        if (v > 1.0f || v < 0.0f) {
            sBlinkDir_unk *= -1.0f;
        }
        float blink = ClampRef_unk(v, 0.0f, 1.0f);
        GXColor color = ToGXColor_unk(*(const Color*)&m14C);
        Material_unk*& material = m15C->mMaterials[0];
        sBlink_unk = blink;
        SetMatColor_unk(material, color);
    }
    MaterialSet_unk* mats = &m104;
    SimpleArray<int>* matRemap = &m104.m08[mtx->m48];
    if (m138 != 0) {
        mats = m138;
        matRemap = &m138->m08[mtx->m48];
    }
    if (view->GetPass_unk() == 5) {
        mats = m160;
        matRemap = &m160->m08[mtx->m48];
    } else if (view->GetPass_unk() == 10) {
        mats = m15C;
        matRemap = &m15C->m08[mtx->m48];
    }
    DrawEntry_unk entry(&lod->mHandle, (Mtx*)mtx, (Mtx*)m58, (int)mtx->mNodes.mData, (DrawColor_unk*)&mtx->m38,
                        (DrawMaterials_unk*)mats, (DrawRemap_unk*)matRemap, &GetModel_unk()->fn_80094F98(), remap, mFlags,
                        SceneOr_unk(m1DC),
                        (int)m208.get(), &DrawCallback_unk(mCallback));
    SetNodeShow_unk(entry, mEC.mData, m20C_7);
    if (mFlag5_unk && mFlag4_unk && RenderManager::instance_->GetPass_unk() == 3) {
        entry.m4C = 0;
    } else {
        entry.m4C = mF4.mData;
    }
    SetDrawNodes_unk(entry, lod->mHandle.fn_804761CC(), lod->mHandle.fn_804761E8());
    if (lod == &m1C4) {
        entry.m58 = 1;
    }
    entry.m5C = (void*)m1E0;
    int pass = RenderManager::instance_->GetPass_unk();
    if (pass == 8) {
        entry.m00 = 2;
    } else if (pass == 10) {
        entry.m00 = 1;
    } else if (pass == 6) {
        entry.m00 = 1;
    } else if (pass == 9) {
        entry.m00 = 4;
    } else if (pass == 0) {
        if ((mFlags & 0x80) == 0x80) {
            lbl_8087EEE0->fn_80076760(6, 2);
        } else {
            lbl_8087EEE0->fn_80076760(6, 1);
        }
    }
    fn_8009B93C(&entry);
}
} // namespace atn


// inferred: corners of the box of the meshes of a joint by value (names invented)
static inline atn::Vector3 JointBoxMin_unk(const ModelJoint_unk* joint) {
    return joint->m58;
}
static inline atn::Vector3 JointBoxMax_unk(const ModelJoint_unk* joint) {
    return joint->m64;
}

// inferred: adds to `out` the world boxes of the joints of the tree from `node` (and its next siblings) whose
// bounding sphere is in the frustum; `arg` (the view matrix of vf14) is passed down unused. fn_8008F5F8 is inline (the original
// expands it here and keeps its weak copy right after this function)
void atn::ModelBase::fn_8008EEDC(const atn::ModelBase::NodeRes_unk* node, const atn::Matrix3x4* arg, const Frustum_unk* frustum, atn::AABB_unk* out) {
    using namespace atn;
    ModelLod_unk* lod = &this->mLods[this->mMtx.m48];
    while (node != 0) {
        bool visible = node->m2C != 0;
        if (node->m70 == 0) {
            visible = false;
        }
        if (visible) {
            Sphere sphere;
            sphere.mCenter = (JointBoxMin_unk(node) + JointBoxMax_unk(node)) * 0.5f;
            sphere.mRadius = PSVECMag(&(JointBoxMin_unk(node) - JointBoxMax_unk(node))) * 0.5f;
            sphere.mRadius *= this->mAC;
            PSMTXMultVec(this->mMtx.mNodes.mData[node->m18].m, &sphere.mCenter, &sphere.mCenter);
            if (frustum->fn_8004FF58(&sphere)) {
                AABB_unk box;
                box.mMin = JointBoxMin_unk(node);
                box.mMax = JointBoxMax_unk(node);
                box = box.fn_80070B60(this->mAC);
                box = fn_8008F5F8(box, this->mMtx.mNodes.mData[node->m18]);
                *out = out->Merge_unk(box);
            }
        }
        if (node->m20 != -1) {
            fn_8008EEDC(((ModelBase::Res_unk*)lod->m08)->m48[node->m20], arg, frustum, out);
        }
        node = (node->m24 != -1) ? ((ModelBase::Res_unk*)lod->m08)->m48[node->m24] : 0;
    }
}

namespace atn {

// inferred: shadow caster test of atn/LayerShadow.cpp: bounding sphere of the model in world space (the one
// of the shadow model in the shadow pass), culled by the frustum and by the shadow distance from the camera
// position `pos`; when `bounds` is given, writes the box of the caster: the box of the sphere for a small
// model, else the boxes of the visible joints (fn_8008EEDC, which gets `view` unused)
// inferred: the level of detail is kept as the model moved `level` entries of mLods (mLods[0] of it is
// mLods[level]): the original adds only level * 0x58 to `this` (r31) and reads the entry with the offset of mLods;
// about 120 plain forms put it below the parameters
int ModelBase::vf14(const Matrix3x4* view, const Vector3* pos, const Frustum_unk* frustum, AABB_unk* bounds) {
    ModelBase* lod;
    Sphere sphere;
    lod = (ModelBase*)((char*)this + mMtx.m48 * sizeof(ModelLod_unk));
    if (mFlag5_unk && mFlag4_unk && RenderManager::instance_->GetPass_unk() == 3) {
        sphere = ShadowSphere_unk(this);
    } else {
        sphere = GetModel_unk()->fn_80094F98();
    }
    if (!frustum->fn_8004FF58(&sphere)) {
        return 0;
    }
    if (Distance_unk(*pos, sphere.mCenter) > lbl_8087EFA8->m104.mCullDist) {
        return 0;
    }
    if (bounds != 0) {
        if (sphere.mRadius < 15.0f * mAC) {
            float r = sphere.mRadius;
            AABB_unk box;
            VecAssign_unk(box.mMin, sphere.mCenter - Vector3(r, r, r));
            box.mMax = sphere.mCenter + Vector3(r, r, r);
            *bounds = box;
        } else {
            NodeRes_unk* root = ((Res_unk*)lod->mLods[0].m08)->m48[0];
            bounds->mMin = Vector3(1e16f, 1e16f, 1e16f);
            bounds->mMax = Vector3(-1e16f, -1e16f, -1e16f);
            fn_8008EEDC(root, view, frustum, bounds);
        }
    }
    return 1;
}

void ModelBase::vf1C() {
}

void ModelBase::CalcMatrixStack(const MotionBuffer* motion, ModelNodeCallback_unk callback) {
    Mtx_unk* mtx = GetMtx_unk();
    int lod = mtx->m48;
    const int* remap = mLods[lod].m10.mData;
    Res_unk* data = (Res_unk*)mLods[lod].m08;
    if (data == 0) {
        return;
    }
    ModelPose_unk pose(data, mtx->mNodes.mData, remap, mB8, mCC.mData, mCC.mSize);
    if (!callback.empty()) {
        pose.fn_80090584(callback);
    }
    if (mD8.mSize != 0) {
        pose.SetEdits_unk(mE4.mData, mD8.mData, mD8.mSize);
    }
    if (motion == 0) {
        pose.fn_8009A584(*mtx);
    } else {
        pose.fn_8009A5A8(*mtx, motion);
    }
}
} // namespace atn

ModelPose_unk::ModelPose_unk(ModelData_unk* model, atn::Matrix3x4* matrices, const int* remap,
                             atn::ModelNodeCallback_unk callback, const unsigned int* extra, int extraCount)
    : m00(model), m04(matrices), m08(remap), m0C(0), m10(0), m14(0), m18(callback), m40(extra), m44(extraCount),
      m48(0) {}

void ModelPose_unk::fn_80090584(atn::ModelNodeCallback_unk callback) {
    m2C = callback;
}

namespace atn {

// inferred: applies `m` to the world matrix and to every node matrix
void ModelBase::fn_8009076C(const Mtx m) {
    Mtx_unk* mtx = &mMtx;
    Res_unk* data;
    const int* remap = mLods[mMtx.m48].m10.mData;
    data = (Res_unk*)mLods[mMtx.m48].m08;
    Mtx t;
    PSMTXConcat(mtx->m, m, t);
    if (remap != 0) {
        for (int n = data->m44; n > 0; n--, remap++) {
            Matrix3x4* node = &mtx->mNodes.mData[*remap];
            PSMTXConcat(t, node->m, node->m);
        }
    } else {
        int n = data->m44;
        for (int i = 0; n > 0; n--, i++) {
            Matrix3x4* node = &mtx->mNodes.mData[i];
            PSMTXConcat(t, node->m, node->m);
        }
    }
}
} // namespace atn

// inferred: out[i] = root * b[remap[i]] * a[i]
extern "C" void fn_80090834(atn::Matrix3x4* out, const atn::Matrix3x4* a, const atn::Matrix3x4* b, const int* remap,
                            unsigned int n, const atn::Matrix3x4& root) {
    for (unsigned int i = 0; i < n; i++) {
        atn::Matrix3x4 r;
        atn::Matrix3x4 t;
        PSMTXConcat(b[remap[i]].m, a[i].m, t.m);
        PSMTXConcat(root.m, t.m, r.m);
        out[i] = r;
    }
}

// inferred: out[i] = root * b[i] * a[i]
extern "C" void fn_800908FC(atn::Matrix3x4* out, const atn::Matrix3x4* a, const atn::Matrix3x4* b, unsigned int n,
                            const atn::Matrix3x4& root) {
    for (unsigned int i = 0; i < n; i++) {
        atn::Matrix3x4 r;
        atn::Matrix3x4 t;
        PSMTXConcat(b[i].m, a[i].m, t.m);
        PSMTXConcat(root.m, t.m, r.m);
        out[i] = r;
    }
}

// inferred: skinning weights of a vertex block with two joints (0x14 bytes); names invented
struct SkinWeight2_unk {
    int m00;
    int mIndex0;
    float mWeight0;
    int mIndex1;
    float mWeight1;
};

// inferred: matrix scaled by a weight, through the constructor of 12 floats (the temporary is stored whole; name invented)
inline atn::Matrix3x4 MulMtxScalar_unk(const atn::Matrix3x4& a, float w) {
    return atn::Matrix3x4(a.m[0][0] * w, a.m[0][1] * w, a.m[0][2] * w, a.m[0][3] * w, a.m[1][0] * w, a.m[1][1] * w,
                          a.m[1][2] * w, a.m[1][3] * w, a.m[2][0] * w, a.m[2][1] * w, a.m[2][2] * w, a.m[2][3] * w);
}

// inferred: second inline level (order of the float registers of the products in fn_800909B0; name invented)
inline atn::Matrix3x4 ScaleMtx_unk(const atn::Matrix3x4& a, float w) {
    return MulMtxScalar_unk(a, w);
}

// inferred: copies from the start of the object, as the copy constructor of Matrix3x4 (registers of the products
// in fn_80090C58 and fn_800910D4; name invented)
inline void CopyMtx_unk(atn::Matrix3x4& d, const atn::Matrix3x4& s) {
    __MtxCopy(*(Mtx*)&d, *(const Mtx*)&s);
}

// inferred: name invented
inline void AssignMtx_unk(atn::Matrix3x4& d, const atn::Matrix3x4& s) {
    CopyMtx_unk(d, s);
}

// inferred: element-wise sum (name invented)
inline void AddMtx_unk(atn::Matrix3x4& d, const atn::Matrix3x4& a) {
    d.m[0][0] += a.m[0][0];
    d.m[0][1] += a.m[0][1];
    d.m[0][2] += a.m[0][2];
    d.m[0][3] += a.m[0][3];
    d.m[1][0] += a.m[1][0];
    d.m[1][1] += a.m[1][1];
    d.m[1][2] += a.m[1][2];
    d.m[1][3] += a.m[1][3];
    d.m[2][0] += a.m[2][0];
    d.m[2][1] += a.m[2][1];
    d.m[2][2] += a.m[2][2];
    d.m[2][3] += a.m[2][3];
}

// inferred: out[i] = mats[a] * wa + mats[b] * wb for each weight
// inferred: the weights are not const (with a const pointer MWCC moves the loads of the second matrix above the
// stores of the first one)
extern "C" void fn_800909B0(atn::Matrix3x4* out, const atn::Matrix3x4* mats, SkinWeight2_unk* w, int n) {
    for (int i = 0; i < n; i++) {
        *out = ScaleMtx_unk(mats[w->mIndex0], w->mWeight0);
        AddMtx_unk(*out, ScaleMtx_unk(mats[w->mIndex1], w->mWeight1));
        w++;
        out++;
    }
}

// inferred: skinning weights of a vertex block with three joints (0x1C bytes); names invented
struct SkinWeight3_unk {
    int m00;
    int mIndex0;
    float mWeight0;
    int mIndex1;
    float mWeight1;
    int mIndex2;
    float mWeight2;
};

// inferred: skinning weights of a vertex block with four joints (0x24 bytes); names invented
struct SkinWeight4_unk {
    int m00;
    int mIndex0;
    float mWeight0;
    int mIndex1;
    float mWeight1;
    int mIndex2;
    float mWeight2;
    int mIndex3;
    float mWeight3;
};

// inferred: **out = mats[a] * wa + mats[b] * wb + mats[c] * wc for each weight, advancing *out
extern "C" void fn_80090C58(atn::Matrix3x4** out, const atn::Matrix3x4* mats, const SkinWeight3_unk* w, int n) {
    for (int i = 0; i < n; i++) {
        AssignMtx_unk(**out, ScaleMtx_unk(mats[w->mIndex0], w->mWeight0));
        AddMtx_unk(**out, ScaleMtx_unk(mats[w->mIndex1], w->mWeight1));
        AddMtx_unk(**out, ScaleMtx_unk(mats[w->mIndex2], w->mWeight2));
        w++;
        (*out)++;
    }
}

// inferred: same with four joints
extern "C" void fn_800910D4(atn::Matrix3x4** out, const atn::Matrix3x4* mats, const SkinWeight4_unk* w, int n) {
    for (int i = 0; i < n; i++) {
        AssignMtx_unk(**out, ScaleMtx_unk(mats[w->mIndex0], w->mWeight0));
        AddMtx_unk(**out, ScaleMtx_unk(mats[w->mIndex1], w->mWeight1));
        AddMtx_unk(**out, ScaleMtx_unk(mats[w->mIndex2], w->mWeight2));
        AddMtx_unk(**out, ScaleMtx_unk(mats[w->mIndex3], w->mWeight3));
        w++;
        (*out)++;
    }
}

namespace atn {

// inferred: the two matrices are equal (name invented)
inline bool SameMtx_unk(const Mtx a, const Mtx b) {
    return memcmp(a, b, 0x30) == 0;
}

// inferred: skin matrices of the model for the world matrix m; the node matrices are multiplied in the
// locked cache when they fit in it (0x1800 bytes = 0x80 nodes)
void ModelBase::fn_80091684(const Mtx m, const int* remap) {
    Mtx_unk* mtx = GetMtx_unk();
    m60 = *(const Matrix3x4*)m;
    m5C = mtx->m48;
    ModelLod_unk* lod = &mLods[mtx->m48];
    if (mFlag4_unk && mFlag5_unk && fn_8008B964()->GetPass_unk() == 3) {
        m5C = -1;
        lod = &m1C4;
    }
    bool cached = mtx->mNodes.size() * sizeof(Matrix3x4) <= 0x1800;
    ResMtx_unk* block = ((Res_unk*)lod->m08)->m38;
    Matrix3x4* nodes = mtx->mNodes.GetData_unk();
    Matrix3x4* inv = lod->mHandle.fn_80476130();
    Matrix3x4* skin = (Matrix3x4*)m58;
    DCZeroRange(skin, block->m10 * sizeof(Matrix3x4));
    if (cached) {
        if (remap != 0) {
            fn_8009A504((Mtx*)LOCKED_CACHE_UNK, (const Mtx*)inv, (const Mtx*)nodes, remap, ((Res_unk*)lod->m08)->m44, m60.m);
            for (int i = 0; i < block->mRigidCount; i++) {
                *skin = MulMtx_unk(nodes[remap[block->mRigid[i].mNode]], m60);
                skin++;
            }
        } else {
            fn_8009A490((Mtx*)LOCKED_CACHE_UNK, (const Mtx*)inv, (const Mtx*)nodes, mtx->mNodes.size(), m60.m);
            for (int i = 0; i < block->mRigidCount; i++) {
                *skin = MulMtx_unk(nodes[block->mRigid[i].mNode], m60);
                skin++;
            }
        }
        if (block->mSkin2Count != 0 || block->mSkin3Count != 0 || block->mSkin4Count != 0) {
            fn_8009A0F8(skin, LOCKED_CACHE_UNK, block->mSkin2, block->mSkin2Count);
            skin += block->mSkin2Count;
            fn_8009A2C0(&skin, LOCKED_CACHE_UNK, block->mSkin3, block->mSkin3Count);
            skin += block->mSkin3Count;
            fn_800910D4(&skin, LOCKED_CACHE_UNK, block->mSkin4, block->mSkin4Count);
        }
    } else {
        if (remap != 0) {
            fn_80090834(LOCKED_CACHE_UNK, inv, nodes, remap, ((Res_unk*)lod->m08)->m44, m60);
            for (int i = 0; i < block->mRigidCount; i++) {
                *skin = MulMtx_unk(nodes[remap[block->mRigid[i].mNode]], m60);
                skin++;
            }
        } else {
            fn_800908FC(LOCKED_CACHE_UNK, inv, nodes, mtx->mNodes.size(), m60);
            for (int i = 0; i < block->mRigidCount; i++) {
                *skin = MulMtx_unk(nodes[block->mRigid[i].mNode], m60);
                skin++;
            }
        }
        if (block->mSkin2Count != 0 || block->mSkin3Count != 0 || block->mSkin4Count != 0) {
            fn_800909B0(skin, LOCKED_CACHE_UNK, block->mSkin2, block->mSkin2Count);
            skin += block->mSkin2Count;
            fn_80090C58(&skin, LOCKED_CACHE_UNK, block->mSkin3, block->mSkin3Count);
            skin += block->mSkin3Count;
            fn_800910D4(&skin, LOCKED_CACHE_UNK, block->mSkin4, block->mSkin4Count);
        }
    }
}

// inferred: matrix copy storing the last pair first (0x80091A90); asm approved 2026-12-13 (mixto4, D1 of mixto3),
// only here: no C form gives this store order (the scheduler keeps the order of the asm stores)
inline void __MtxCopyLastFirst_unk(register Mtx dst, register const Mtx src) {
    asm {
        psq_l fp1, 0x00(src), 0, 0
        psq_l fp2, 0x08(src), 0, 0
        psq_l fp3, 0x10(src), 0, 0
        psq_l fp4, 0x18(src), 0, 0
        psq_l fp5, 0x20(src), 0, 0
        psq_l fp6, 0x28(src), 0, 0
        psq_st fp6, 0x28(dst), 0, 0
        psq_st fp1, 0x00(dst), 0, 0
        psq_st fp2, 0x08(dst), 0, 0
        psq_st fp3, 0x10(dst), 0, 0
        psq_st fp4, 0x18(dst), 0, 0
        psq_st fp5, 0x20(dst), 0, 0
    }
}

void ModelBase::fn_80091A90(const Mtx m) {
    if (mFlag4_unk && mFlag5_unk && atn::RenderManager::instance_->m2F8 == 3) {
        fn_80091684(m, m1C4.m10.mData);
        return;
    }
    if (m5C != mMtx.m48) {
        fn_80091684(m, mLods[mMtx.m48].m10.mData);
        return;
    }
    if (SameMtx_unk(m60.m, m)) {
        return;
    }
    Matrix3x4 inv(m60);
    PSMTXInverse(inv.m, inv.m);
    PSMTXConcat(m, inv.m, inv.m);
    __MtxCopyLastFirst_unk(m60.m, m);
    Res_unk* data = (Res_unk*)mLods[0].m08;
    Mtx* skin = (Mtx*)m58;
    if (data->m38->m10 > 1) {
        PSMTXConcatArray(inv.m, skin, skin, data->m38->m10);
    } else {
        PSMTXConcat(inv.m, *skin, *skin);
    }
}

void ModelBase::fn_80091C10(const ModelBase* src, const int* map, int reset) {
    const Matrix3x4* s;
    Res_unk* data = (Res_unk*)mLods[0].m08;
    for (int i = 0; i < data->m44; i++) {
        int index = map[i];
        ModelJoint_unk* joint = data->m48[i];
        if (index == -1) {
            if (reset) {
                mMtx.mNodes.mData[joint->m18].SetIdentity();
            }
        } else {
            if (index < 0) s = 0; else s = &src->mMtx.mNodes[index];
            mMtx.mNodes.mData[joint->m18] = *s;
        }
    }
}

// inferred: index of the material with the given name hash (inline of fn_8009290C)
inline int FindMaterialIndex_unk(Model* model, unsigned int hash) {
    for (unsigned int i = 0; i < model->m104.mMaterials.mSize; i++) {
        if (hash == model->m104.mMaterials.mData[i]->m00) {
            return i;
        }
    }
    return -1;
}

// inferred: material by name hash (inline of fn_800929C0)
inline Material_unk* FindMaterial_unk(Model* model, unsigned int hash) {
    for (unsigned int i = 0; i < model->m104.mMaterials.mSize; i++) {
        Material_unk* m = model->m104.mMaterials.mData[i];
        if (hash == m->m00) {
            return m;
        }
    }
    return 0;
}

// inferred: index of the node edit of a node (the size is read once)
inline int FindEdit_unk(const SimpleVector<Model::NodeEdit_unk>& v, unsigned int hash) {
    int index = -1;
    for (unsigned int i = 0; i < v.mSize; i++) {
        if (hash == v[i].m00) {
            index = i;
            break;
        }
    }
    return index;
}

// inferred: removes an element, moving the next ones down (name invented)
inline void EraseEdit_unk(SimpleVector<Model::NodeEdit_unk>& v, Model::NodeEdit_unk* const& it) {
    Model::NodeEdit_unk* end = v.mData + v.mSize;
    if (it != end) {
        for (unsigned int k = it - v.mData; k < v.mSize - 1; k++) {
            v.mData[k] = v.mData[k + 1];
        }
        v.mSize = v.mSize - 1;
    }
}

// inferred: float colour written to a material as bytes (name invented)
struct ModelColor_unk {
    GXColor ToGX() const {
        GXColor c;
        c.r = (unsigned char)(255.0f * r);
        c.g = (unsigned char)(255.0f * g);
        c.b = (unsigned char)(255.0f * b);
        c.a = (unsigned char)(255.0f * a);
        return c;
    }
    float r, g, b, a;
};

// inferred: appends a bone to the fixed array (name invented)
inline void PushBone_unk(Model* model, PBoneInterface* bone) {
    model->m384.push_back(bone);
}

// NONMATCHING: 83% - the copy of dir is scheduled before the arguments
} // namespace atn

// inferred: out[i] = root * b[i] * a[i]
// NONMATCHING: 97.6% - register allocation of the pointers
extern "C" void DCZeroRange(void* addr, unsigned long size);
extern "C" asm void fn_80099F74(register const SkinWeight2_unk* w, register const atn::Matrix3x4* mats, register atn::Matrix3x4* out, register int n);
extern "C" asm void fn_8009A018(register const SkinWeight3_unk* w, register const atn::Matrix3x4* mats, register atn::Matrix3x4* out, register int n);


// inferred: double-buffered transfer of an array to the locked cache, 32 entries a block (buffers at
// 0xE0001800 and right after the first one); names invented
template <class T>
struct LCStream_unk {
    LCStream_unk(const T* src, int count) {
        mSrc = src;
        mCount = count;
        mIndex = 0;
        mBuf[0] = (T*)0xE0001800;
        mBuf[1] = (T*)(0xE0001800 + 32 * sizeof(T) + 32);
    }
    unsigned long Load_unk(int count) {
        mOffset[mIndex] = (unsigned long)mSrc & 31;
        unsigned long n = LCLoadData(mBuf[mIndex], (char*)mSrc - mOffset[mIndex], count * sizeof(T));
        mSrc += count;
        mCount -= count;
        return n;
    }

    const T* mSrc;
    int mCount;
    int mIndex;
    T* mBuf[2];
    int mOffset[2];
};
extern "C" void fn_80099010(MotionPose_unk* pose, const ModelJoint_unk* joint);

// inferred: quicksort of the engine for the node lists (selection sort up to 20 elements, pivot from the
// median of two positions moved by a rotating offset and the last element); names invented
int lbl_8087D7A8 = -4;

template <class T>
static inline void Swap_unk(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

// inferred: passed as LessU_unk& (Sort_unk<unsigned int, LessU_unk&>, like LessCache_unk of game/GameTask):
// the callers pass the address of an uninitialized local and the recursion forwards it
struct LessU_unk {
    bool operator()(const unsigned int& a, const unsigned int& b) const { return a < b; }
};

template <class T, class C>
void Median3_unk(T* a, T* b, T* c, C& comp) {
    bool ca = !comp(*c, *a);
    bool bc = !comp(*b, *c);
    if (ca && bc) {
        return;
    }
    if (!ca && !bc) {
        Swap_unk(*a, *b);
        return;
    }
    if (comp(*b, *a)) {
        Swap_unk(*a, *b);
    }
    if (ca) {
        Swap_unk(*b, *c);
    } else {
        Swap_unk(*a, *c);
    }
}

template <class T, class Compare>
static inline T* MinElement_unk(T* first, T* last, Compare& comp) {
    T* it;
    T* result = first;
    if (first != last) {
        for (it = first + 1; it != last; it++) {
            if (comp(*it, *result)) {
                result = it;
            }
        }
    }
    return result;
}

template <class T, class Compare>
void Sort_unk(T* first, T* last, Compare comp) {
    while (true) {
        int n = last - first;
        if (n <= 1) {
            return;
        }
        if (n <= 20) {
            if (first != last) {
                for (; first != last - 1; first++) {
                    T* min = MinElement_unk(first, last, comp);
                    if (min != first) {
                        Swap_unk(*min, *first);
                    }
                }
            }
            return;
        }
        T* a = first + (n / 4 + lbl_8087D7A8 % 5);
        if (++lbl_8087D7A8 >= 5) {
            lbl_8087D7A8 = -4;
        }
        int n3 = n * 3 / 4;
        T* b = first + (n3 + lbl_8087D7A8 % 5);
        if (++lbl_8087D7A8 >= 5) {
            lbl_8087D7A8 = -4;
        }
        T* i;
        T* j;
        T* pivot = last - 1;
        Median3_unk(a, b, pivot, comp);
        i = first;
        j = pivot;
        while (comp(*i, *pivot)) {
            i++;
        }
        while (i != --j && !comp(*j, *pivot)) {
        }
        if (i < j) {
            Swap_unk(*i, *j);
            i++;
            while (true) {
                while (comp(*i, *pivot)) {
                    i++;
                }
                while (!comp(*--j, *pivot)) {
                }
                if (i >= j) {
                    break;
                }
                Swap_unk(*i, *j);
                i++;
            }
        }
        if (i == first) {
            T* back = last - 1;
            Swap_unk(*i, *pivot);
            i++;
            if (!comp(*first, *back)) {
                while (i != last && !comp(*first, *i)) {
                    i++;
                }
                if (i < back) {
                    Swap_unk(*i, *back);
                }
            }
            j = back;
            if (i < j) {
                while (true) {
                    while (!comp(*first, *i)) {
                        i++;
                    }
                    while (comp(*first, *--j)) {
                    }
                    if (i >= j) {
                        break;
                    }
                    Swap_unk(*i, *j);
                    i++;
                }
            }
            first = i;
        } else if (i - first < last - i) {
            Sort_unk<T, Compare>(first, i, comp);
            first = i;
        } else {
            Sort_unk<T, Compare>(i, last, comp);
            last = i;
        }
    }
}

namespace atn {

void Model::fn_80091CFC(const char* node) {
    fn_800920B8(fn_800DC6B4(node));
}

// inferred: adds a node to the sorted list of the nodes with the node callback enabled
void Model::fn_800920B8(unsigned int hash) {
    int node = FindNodeRes_unk(GetRes_unk(), hash);
    if (node < 0) {
        return;
    }
    for (unsigned int i = 0; i < mCC.size(); i++) {
        if (node == mCC[i]) {
            return;
        }
    }
    mCC.push_back(node);
    LessU_unk less;
    Sort_unk<unsigned int, LessU_unk&>(mCC.mData, mCC.mData + mCC.mSize, less);
}

// RSO: GetNodeNoByName__Q23atn9ModelBaseCFPCci
int ModelBase::GetNodeNoByName(const char* name, int lod) const {
    return FindNode_unk(this, fn_800DC6B4(name), lod);
}

int Model::fn_800928B0(unsigned int hash, int lod) {
    return FindNode_unk(this, hash, lod);
}

int Model::fn_8009290C(unsigned int hash) {
    for (unsigned int i = 0; i < m104.mMaterials.mSize; i++) {
        if (hash == m104.mMaterials.mData[i]->m00) {
            return i;
        }
    }
    return -1;
}

Material_unk* Model::fn_80092954(const char* name) {
    return FindMaterial_unk(this, fn_800DC6B4(name));
}

// inferred: material with the given name hash
Material_unk* Model::fn_800929C0(unsigned int hash) {
    for (unsigned int i = 0; i < m104.mMaterials.mSize; i++) {
        Material_unk* m = m104.mMaterials.mData[i];
        if (hash == m->m00) {
            return m;
        }
    }
    return 0;
}

// inferred: sets the alpha of every material
void Model::fn_80092A00(float alpha) {
    for (unsigned int i = 0; i < m104.mMaterials.mSize; i++) {
        m104.mMaterials.mData[i]->m3C = (int)(255.0f * alpha);
    }
}

extern "C" double tan(double x);

// inferred: picks the level of detail from the distance of the bounding sphere to the camera, scaled by
// the field of view (the bounding sphere fn_80094F98 is inlined, as in the original)
void Model::fn_80092A4C() {
    if (m20C_23_16 <= 1) {
        return;
    }
    Sphere_unk sphere = fn_80094F98();
    const Camera& camera = RenderManager::instance_->mCamera;
    Vector3 d = sphere.mCenter - camera.mPos;
    float dist = PSVECMag(&d) - sphere.mRadius;
    m20C_15_8 = mMtx.m48;
    float min = 0.0f;
    min = min > dist ? min : dist;
    float t0 = tan(1.0471976f); // inferred: 60 degrees
    float t1 = tan(camera.GetFovy_unk());
    mMtx.m48 = m20C_23_16 - 1;
    float limit = min * (t1 / t0);
    while (mMtx.m48 != 0) {
        float lod = mLods[mMtx.m48].m0C;
        if ((float)__fabs(lod) < 1.1920929e-07f) {
            lod = lbl_8087EFA8->m20C[mMtx.m48 - 1]; // inferred: "LOD: Distance 1-3" of the render settings
        }
        if (lod <= limit) {
            break;
        }
        mMtx.m48--;
    }
}

void ModelBase::fn_80092EC8(const char* path) {
    mFlag4_unk = 1;
    mFlag5_unk = 1;
    m1C4.mHandle.vf0C(path);
    m1C4.m0C = 0.0f;
    m1C4.m08 = 0;
}

void ModelBase::fn_80092F1C(const char* path, const char* node, float distance) {
    int n = m20C_23_16;
    m20C_23_16 = n + 1;
    ModelLod_unk* lod = &mLods[n];
    lod->mHandle.vf0C(path);
    lod->m0C = distance;
    lod->m08 = 0;
}

void ModelBase::fn_80092F90() {
    ModelLod_unk* lod = &mLods[1];
    for (int i = 1; i < m20C_23_16; lod++, i++) {
        lod->mHandle.fn_80473F88();
        lod->m08 = 0;
    }
    m20C_23_16 = 1;
}

void Model::fn_80093014(int on) {
    mFlag1_unk = on;
    if (mFlag1_unk) {
        m20C_31_24 = 5;
    }
}

// inferred: a local pointer to the entry inside the second loop (r30 as in the original)
void ModelBase::fn_8009303C() {
    for (int j = mFlag1_unk != 0; j < m20C_23_16; j++) {
        mLods[j].m08 = mLods[j].mHandle.fn_80475DF8();
    }
    for (int i = mFlag1_unk != 0; i < m20C_23_16; i++) {
        ModelLod_unk* lod = &mLods[i];
        if (lod->m08 != 0) {
            fn_80093158(lod);
        }
    }
    if (mFlag5_unk && !mFlag1_unk) {
        m1C4.m08 = m1C4.mHandle.fn_80475DF8();
        fn_80093158(&m1C4);
    }
}

// inferred: index of the joint with the given name hash (-1: none or no data)
static inline int FindJointIndex_unk(ModelData_unk* res, unsigned int hash) {
    if (res == 0) {
        return -1;
    }
    for (int j = 0; j < res->m44; j++) {
        if (hash == res->m48[j]->m14) {
            return j;
        }
    }
    return -1;
}

// inferred: position of the extension of a file name; name invented
static inline unsigned long FindDot_unk(const std::string& name) {
    return name.find('.');
}

// inferred: maps the joints of a level of detail to the joints of the main model (by name hash; a
// joint named as the level file maps to the joint named as the main file)
void ModelBase::fn_80093158(ModelLod_unk* lod) {
    ModelLod_unk* main = &mLods[0];
    std::string lodName = fn_8006B174(std::string(lod->mHandle.fn_80473F18()));
    lodName = lodName.substr(0, FindDot_unk(lodName));
    if (lod != main) {
        lod->m10.Resize_unk(((Res_unk*)lod->m08)->m44, 6, 0);
    }
    std::string mainName = fn_8006B174(std::string(main->mHandle.fn_80473F18()));
    mainName = mainName.substr(0, FindDot_unk(mainName));
    unsigned int hash = fn_800DC6B4(mainName.c_str());
    int root = FindJointIndex_unk(GetRes_unk(), hash);
    for (int i = 0; i < ((Res_unk*)lod->m08)->m44; i++) {
        ModelJoint_unk* joint = ((Res_unk*)lod->m08)->m48[i];
        if (lod == main) {
            continue;
        }
        lod->m10[i] = -1;
        Res_unk* mres = GetRes_unk();
        for (int j = 0; j < mres->m44; j++) {
            if (joint->m14 == mres->m48[j]->m14) {
                lod->m10[i] = j;
                break;
            }
        }
        if (lod->m10[i] == -1 && lodName == (const char*)joint->m10) {
            lod->m10[i] = root;
        }
        if (lod->m10[i] == -1) {
            char msg[0x100];
            sprintf(msg, "LOD Node '%s' not found in model %s", (const char*)joint->m10, mLods[0].mHandle.fn_80473F18());
            lbl_8087EEB8->fn_800697D8(msg);
        }
    }
}

// inferred: debug code without callers that the linker removes: in the original its strings stay in the
// pool between "LOD Node..." and "eye_L" (0x1A6-0x24C of @stringBase0: a range check of std::string, the
// names of the material flags and a range check of std::vector). Name and body invented.
void ModelDebugFlags_unk(DebugMessages_unk* out, unsigned int pos, unsigned int size, unsigned int n) {
    if (pos > size) {
        __msl_error("basic_string: out_of_range");
    }
    out->fn_800697D8("color");
    out->fn_800697D8("outline_LS");
    out->fn_800697D8("Flags");
    out->fn_800697D8("Shadow Caster");
    out->fn_800697D8("Shadow Receiver");
    out->fn_800697D8("Coverage Receiver");
    out->fn_800697D8("Reflect");
    out->fn_800697D8("Refract");
    out->fn_800697D8("Force Reflect/Refract");
    out->fn_800697D8("Occluder");
    out->fn_800697D8("Inverted");
    out->fn_800697D8("Shadow Proj");
    if (n > size) {
        __msl_error("vector length error");
    }
}

void Model::fn_8009373C(const char* name, int show) {
    int i = FindNode_unk(this, fn_800DC6B4(name), 0);
    if (i >= 0) {
        mEC.mData[i] = show != 0;
    }
}

void Model::fn_800937E8(unsigned int hash, int show) {
    int i = FindNode_unk(this, hash, 0);
    if (i >= 0) {
        mEC.mData[i] = show != 0;
    }
}

void Model::fn_8009385C(unsigned int hash, bool show, int children, int siblings) {
    fn_80093A1C(fn_800928B0(hash, 0), show, children, siblings);
}

void Model::fn_80093A1C(int node, bool show, int children, int siblings) {
    while (node >= 0) {
        ModelJoint_unk* joint = LodRes_unk(this, 0)->m48[node];
        fn_800937E8(joint->m14, show);
        if (children && joint->m20 >= 0) {
            fn_80093A1C(joint->m20, show, 1, 1);
        }
        if (!siblings) {
            break;
        }
        node = joint->m24;
    }
}

void Model::fn_80093B88(const char* name) {
    int i = FindNode_unk(this, fn_800DC6B4(name), 0);
    if (i >= 0) {
        mEC.mData[i] = 1;
    }
}

void Model::fn_80093C20(unsigned int hash) {
    int i = FindNode_unk(this, hash, 0);
    if (i >= 0) {
        mEC.mData[i] = 1;
    }
}

int Model::fn_80093C8C(const char* name) {
    int i = FindNode_unk(this, fn_800DC6B4(name), 0);
    if (i >= 0) {
        return mEC.mData[i];
    }
    return 1;
}

int Model::fn_80093D28(unsigned int hash) {
    int i = FindNode_unk(this, hash, 0);
    if (i >= 0) {
        return mEC.mData[i];
    }
    return 1;
}

void Model::fn_80093D98(const char* name, int show) {
    int i = FindMaterialIndex_unk(this, fn_800DC6B4(name));
    if (i >= 0) {
        mF4.mData[i] = show != 0;
    }
}

void Model::fn_80093E30(unsigned int hash, int show) {
    int i = FindMaterialIndex_unk(this, hash);
    if (i >= 0) {
        mF4.mData[i] = show != 0;
    }
}

int Model::fn_80093E90(unsigned int hash) {
    int i = FindMaterialIndex_unk(this, hash);
    if (i >= 0) {
        return mF4.mData[i];
    }
    return 0;
}

void Model::fn_80093EEC(int show) {
    unsigned char on = show != 0;
    for (unsigned int i = 0; i < m104.mMaterials.mSize; i++) {
        mF4.mData[i] = on;
    }
}

void Model::fn_80093F1C(const char* name, const atn::Vector3& a, const atn::Vector3& b, const atn::Vector3& c,
                        int flags) {
    NodeEdit_unk edit;
    fn_80089D70(&edit, name, a, b, c, flags);
    fn_80093F58(&edit);
}

// inferred: sets the node edit of a node: replaces the one with the same node name or adds it and points
// the node at it
void Model::fn_80093F58(const void* p) {
    const NodeEdit_unk* edit = (const NodeEdit_unk*)p;
    for (unsigned int i = 0; i < mD8.size(); i++) {
        NodeEdit_unk* e = &mD8[i];
        if (edit->m00 == e->m00) {
            *e = *edit;
            return;
        }
    }
    mD8.push_back(*edit);
    Res_unk* res = GetRes_unk();
    for (int j = 0; j < res->m44; j++) {
        if (edit->m00 == res->m48[j]->m14) {
            mE4.mData[j] = mD8.mSize - 1;
            return;
        }
    }
}

// inferred: replaces the node edits and rebuilds the node -> edit table
void Model::fn_80094420(const SimpleVector<NodeEdit_unk>& edits) {
    Res_unk* res;
    mD8.clear();
    for (int i = 0; i < GetRes_unk()->m44; i++) {
        mE4[i] = -1;
    }
    mD8 = edits;
    for (unsigned int i = 0; i < mD8.mSize; i++) {
        res = GetRes_unk();
        for (int j = 0; j < res->m44; j++) {
            if (res->m48[j]->m14 == mD8[i].m00) {
                mE4.mData[j] = i;
                break;
            }
        }
    }
}

void Model::fn_80094778(const char* name) {
    int index = FindEdit_unk(mD8, fn_800DC6B4(name));
    if (index >= 0) {
        EraseEdit_unk(mD8, &mD8.mData[index]);
        for (int i = 0; i < ((Res_unk*)mLods[0].m08)->m44; i++) {
            short v = mE4[i];
            if (index == v) {
                mE4[i] = -1;
            } else if (v > index) {
                mE4[i] = v - 1;
            }
        }
    }
}

Model::NodeEdit_unk* Model::fn_800948F0(const char* name) {
    unsigned int hash = fn_800DC6B4(name);
    for (unsigned int i = 0; i < mD8.mSize; i++) {
        if (hash == mD8[i].m00) {
            return &mD8.mData[i];
        }
    }
    return 0;
}

void Model::fn_80094958(const char* name, const void* a, const void* b, const void* c) {
    unsigned int hash = fn_800DC6B4(name);
    for (unsigned int i = 0; i < m104.mMaterials.size(); i++) {
        Material_unk* m = m104.mMaterials.mData[i];
        if (m->m00 == hash) {
            m->mColor = ((const ModelColor_unk*)a)->ToGX();
            m->m20 = ((const ModelColor_unk*)b)->ToGX();
            m->m1C = ((const ModelColor_unk*)c)->ToGX();
        }
    }
}

Material_unk* Model::fn_80094B6C(const char* name) {
    unsigned int hash = fn_800DC6B4(name);
    for (unsigned int i = 0; i < m104.mMaterials.mSize; i++) {
        Material_unk* m = m104.mMaterials.mData[i];
        if (m->m00 == hash) {
            return m;
        }
    }
    return 0;
}

void Model::fn_80094BD8(int mode) {
    if (mode == 4) {
        unsigned int n = m104.mMaterials.mSize;
        for (unsigned int i = 0; i < n; i++) {
            Material_unk* m = m104.mMaterials.mData[i];
            if ((int)m->m14_0 == 1) {
                m->fn_8007FAF0(7);
                m->m48 |= 2;
            } else if ((int)m->m14_12 == 1) {
                m->m44 = -1;
            } else {
                m->fn_8007FAF0(mode);
                m->m48 |= 2;
            }
        }
    } else if (mode == 3) {
        unsigned int n = m104.mMaterials.mSize;
        for (unsigned int i = 0; i < n; i++) {
            Material_unk* m = m104.mMaterials.mData[i];
            if ((int)m->m14_0 == 1) {
                m->fn_8007FAF0(8);
                m->m48 = m->m48 & 0xFFFFFFFD;
            }
        }
    } else if (mode == 1) {
        unsigned int n = m104.mMaterials.mSize;
        for (unsigned int i = 0; i < n; i++) {
            Material_unk* m = m104.mMaterials.mData[i];
            if ((int)m->m14_0 == 1) {
                m->fn_8007FAF0(8);
                m->m48 = m->m48 & 0xFFFFFFFD;
            } else if ((m->m48 & ~2) == 0) {
                m->m44 = -1;
            } else {
                m->fn_8007FAF0(1);
                m->m48 = m->m48 & 0xFFFFFFFD;
            }
        }
    }
    fn_8008C850(&m104);
}

void Model::fn_80094D88(int arg, int flag, int a, int b, int c) {
    unsigned int n = m104.mMaterials.mSize;
    for (unsigned int i = 0; i < n; i++) {
        Material_unk* m = m104.mMaterials.mData[i];
        m->fn_8007FAF0(arg);
        int mode = 3;
        if (flag != 0) {
            mode = 0;
        }
        m->m4C = mode;
        m->m14_20 = a == 0;
        m->m14_21 = b == 0;
        m->m14_25 = c == 0;
    }
    fn_8008C850(&m104);
}

void Model::fn_80094E2C(int value) {
    unsigned int n = m104.mMaterials.mSize;
    for (unsigned int i = 0; i < n; i++) {
        m104.mMaterials.mData[i]->m34 = value;
    }
}

void Model::fn_80094F14(float u, float v) {
    for (unsigned int i = 0; i < m104.mMaterials.mSize; i++) {
        m104.mMaterials.mData[i]->fn_80081514(u, v);
    }
}

// inferred: bounding sphere in world space: the center of the box through the world matrix, or the
// matrix of the node mB0 (the middle of the nodes mB0 and mB4 if both are set)
Model::Sphere_unk Model::fn_80094F98() const {
    Matrix3x4 mtx = mMtx;
    if (mB0 >= 0) {
        if (mB4 >= 0) {
            mtx = MtxScale_unk(MtxAdd_unk(mMtx.mNodes[mB0], mMtx.mNodes[mB4]), 0.5f);
        } else {
            mtx = mMtx.mNodes[mB0];
        }
    }
    float scale = m54 * mAC;
    Sphere_unk sphere;
    sphere.mCenter = MulPoint_unk(mtx, mSphere.mCenter);
    sphere.mRadius = mSphere.mRadius * scale;
    return sphere;
}

// inferred: over the inline budget (R3) as the original: every accessor, matrix product and box
// assignment is called out of line (weak copies 0x8008CD50, 0x8008E2E0, 0x80091C00, 0x800952F8...)
AABB_unk Model::fn_80095300() {
    AABB_unk box;
    box.mMin = fn_8000DD04()->GetMin_unk();
    box.mMax = fn_8000DD04()->GetMax_unk();
    int n;
    Mtx_unk* mtx = GetMtx_unk();
    Matrix3x4 world(mtx->m);
    if (mB0 >= 0) {
        Matrix3x4* inv = mLods[0].mHandle.fn_80476130();
        if (mB4 >= 0) {
            n = mB0;
            Matrix3x4 m0 = MulMtx_unk(inv[n], mtx->mNodes[n]);
            AABB_unk a = box.fn_80070B60(mAC);
            a = fn_8008F5F8(a, m0);
            n = mB4;
            Matrix3x4 m1 = MulMtx_unk(inv[n], mtx->mNodes[n]);
            AABB_unk b = box.fn_80070B60(mAC);
            b = fn_8008F5F8(b, m1);
            box = a.Merge_unk(b);
            return box;
        }
        n = mB0;
        world = MulMtx_unk(inv[n], mtx->mNodes[n]);
    }
    box = box.fn_80070B60(mAC);
    box = fn_8008F5F8(box, world);
    return box;
}

// inferred: sets an external texture with a UV scale and offset on the materials that take one
void Model::fn_800954DC(void* tex, Vector2_unk uv, float scale) {
    if (tex == 0) {
        return;
    }
    unsigned int n = m104.mMaterials.mSize;
    for (unsigned int i = 0; i < n; i++) {
        Material_unk* m = m104.mMaterials.mData[i];
        int stage = m104.m28.mData[i];
        if (stage > -1) {
            TexStage_unk* st = &m->m0C[stage];
            st->SetScaleU(scale);
            st->SetScaleV(scale);
            st->SetTransU(uv.x);
            st->SetTransV(uv.y);
            if (st->mOwnsTexture && st->mTexture != 0) {
                delete st->mTexture;
                st->mOwnsTexture = 0;
                st->mTexture = 0;
            }
            st->mTexture = (Texture_unk*)tex;
        }
    }
}

void ModelBase::fn_80095750(const char* name, ITextureCompositor* tex) {
    ModelComposite_unk* e = new ((MemoryTag)6, "", "", 0) ModelComposite_unk;
    e->mName = name;
    e->m0C = fn_800DC6B4(name);
    e->m10 = tex;
    tex->mHandle.AddRef_unk();
    e->m14.mEntry = tex->mHandle.mEntry;
    m1E4.push_back(e);
}

Texture_unk* ModelBase::fn_80095B08(const std::string& name) {
    if (m1E4.mSize != 0) {
        unsigned int hash = fn_800DC6B4(name.c_str());
        for (unsigned int i = 0; i < m1E4.mSize; i++) {
            if (hash == m1E4[i]->m0C && name == m1E4[i]->mName) {
                return m1E4[i]->m14.fn_800D8808();
            }
        }
    }
    return 0;
}

void ModelBase::fn_80095CD0() {
    for (unsigned int i = 0; i < m104.mMaterials.mSize; i++) {
        if (m104.mMaterials.mData[i]->m4B != 0) {
            m104.mMaterials.mData[i]->fn_80080048(1.0f / 30.0f);
        }
    }
}

// inferred: bounds follow nodes `node` and `parent` (mB0/mB4); moves the bounding center to their midpoint
void Model::fn_80095D44(int node, int parent) {
    mB0 = node;
    mB4 = parent;
    if (node >= 0) {
        if (parent >= 0) {
            mSphere.mCenter -= (((const Matrix3x4*)GetNodeMtx_unk(node))->GetTrans_unk() +
                    ((const Matrix3x4*)GetNodeMtx_unk(parent))->GetTrans_unk()) *
                       0.5f -
                   mMtx.GetTrans_unk();
        } else {
            mSphere.mCenter -= ((const Matrix3x4*)GetNodeMtx_unk(node))->GetTrans_unk() - mMtx.GetTrans_unk();
        }
    }
}

// inferred: copies a camera into the model's own camera (if it has one) and flags it (0x80000). Declared
// extern "C" in atn/Camera_unk.h, the callers (game/CharaTask.cpp, gmk/AutomaticDoor.cpp, Event/DialogHead.cpp) use
// that name. The test is the boolean conversion of boost::scoped_ptr (__ptmf_test of &scoped_ptr::get).
// The copy goes through ModelCamera_unk (the implicit operator= of the parameter type copies in another order).
extern "C" void fn_80095F10(void* model, ModelCameraParam_unk* param) {
    ModelBase* base = (ModelBase*)model;
    if (base->m208) {
        *base->m208 = *(const ModelCamera_unk*)param;
        base->mFlags |= 0x80000;
    }
}

// inferred: collects the path hashes of the resources of the model (levels, materials, stage textures)
// into `list` and the composite textures into `arg` (a second SimpleVector<unsigned int>)
void Model::fn_80096218(SimpleVector<unsigned int>* list, void* arg) {
    for (int i = 0; i < m20C_23_16; i++) {
        list->push_back(mLods[i].mHandle.fn_80473F34());
    }
    list->push_back(mFC.fn_80473F34());
    for (unsigned int i = 0; i < m104.mMaterials.mSize; i++) {
        for (int j = 0; j < m104.mMaterials.mData[i]->m4A; j++) {
            Texture_unk* tex = m104.mMaterials.mData[i]->m0C[j].mTexture;
            if (tex != 0) {
                list->push_back(tex->m20.fn_80473F34());
            }
        }
    }
    // inferred: a list of cache entries (own instantiation: its reserve strings are at 0x8087D7CC; with the
    // entry pointer type the value is loaded later than in the original)
    SimpleVector<unsigned long>* composites = (SimpleVector<unsigned long>*)arg;
    for (unsigned int i = 0; i < m1E4.size(); i++) {
        composites->push_back((unsigned long)m1E4[i]->m14.mEntry);
    }
}

// inferred: the motion slots are built with the out-of-line constructor of MotionSlot_unk (0x800A03A0).
// Pending (unit, not this function): the "" of the pool is at 0xA in the original.
Model::Model(int flags, int motions)
    : ModelBase(flags), m34C(1), m350(1.0f), m3A8(0.0f, 0.0f, 0.0f), m3B4(0.0f), m3B8(0.0f), m3BC(0),
      m3C0(-1), m3C4(0.0f) {
    m3C8[0] = 0;
    NewNodePoses_unk();
    for (int i = 0; i < 6; i++) {
        mTracks[i].m00 = -1;
        mTracks[i].m08 = 0.0f;
        mTracks[i].m0C = 1.0f;
        mTracks[i].m18 = 1;
        mTracks[i].m10 = 0.0f;
        mTracks[i].m14 = 0.1f;
        mTracks[i].m1C = 1.0f;
        mTracks[i].m20 = 1.0f;
        mTracks[i].m04 = 0;
        mTracks[i].m24 = 0;
        mTracks[i].m28 = 0.0f;
        mTracks[i].m2C = 0.0f;
    }
    if ((mFlags & 1) != 1) {
        m224.Resize_unk(motions, 11);
    }
}

Model::~Model() {
    for (unsigned int i = 0; i < m384.mSize; i++) {
        delete m384.mData[i];
    }
}

void Model::fn_800973C0(CsvTab* csv) {
    if (m384.size() < 8) {
        int type = fn_800DC12C(csv->fn_8005B9CC());
        if (type == 0) {
            PBoneInterface* bone = new ((MemoryTag)6, "", "", 0) PBoneBasic;
            bone->vf1C(this, csv);
            PushBone_unk(this, bone);
        } else if (type == 1) {
            PBoneInterface* bone = new ((MemoryTag)6, "", "", 0) PBoneOutForce;
            bone->vf1C(this, csv);
            PushBone_unk(this, bone);
        }
    }
}

void Model::fn_80097510() {
    for (unsigned int i = 0; i < m384.mSize; i++) {
        m384.mData[i]->vf0C();
    }
}

// inferred: pushes the physics bones in the wind direction (random strength and angle) and updates them
void Model::fn_8009757C() {
    for (unsigned int i = 0; i < m384.mSize; i++) {
        if (m3BC > 0) {
            Vector3 dir(m3A8);
            float b;
            float a = m3B4;
            b = m3B8;
            dir *= (a - b) * (rand() / 32767.0f) + b;
            Mtx rot;
            PSMTXRotRad(rot, 'y', 0.08726646f * ((rand() % 1001) / 1000.0f));
            PSMTXMultVec(rot, &dir, &dir);
            m384.mData[i]->vf28(dir);
        }
        m384.mData[i]->vf10();
    }
    m3BC--;
}

void Model::fn_80097750(atn::Vector3& dir, float a, float b, int c) {
    atn::Vector3 n(dir);
    n.Normalize_unk();
    m3A8 = n;
    m3B4 = a;
    m3B8 = b;
    m3BC = c;
}

// inferred: motion command of every motion slot (name invented)
inline void InitCmds_unk(Model* model) {
    for (unsigned int i = 0; i < model->m224.size(); i++) {
        model->m354.mData[i].fn_800A0A68(model, &model->m224.mData[i].mMotion);
    }
}
// inferred: rebuilds the per-node arrays from the loaded data and the motion commands of the slots
void Model::vf24() {
    Res_unk* res = (Res_unk*)mLods[0].m08;
    if (res == 0) {
        return;
    }
    if ((mFlags & 1) != 1) {
        m214.Resize_unk(res->m44, 0xb);
        m21C.Resize_unk(((Res_unk*)mLods[0].m08)->m44, 0xb);
    }
    if ((mFlags & 1) != 1) {
        m354.Resize_unk(m224.mSize, 6);
        InitCmds_unk(this);
    }
}

void Model::fn_80097A20(unsigned int motion) {
    LH_Motion* slot = &m224.mData[motion].GetMotion_unk();
    slot->fn_80473F88();
    slot->m08 = 0;
    m354.mData[motion].fn_800A1060();
}

void Model::fn_80097A88(int motion, const char* path) {
    m224.mData[motion].GetMotion_unk().fn_800A03E4(path);
}

void Model::fn_80097A9C(int motion, const LH_Motion* src) {
    if ((int)m224.mSize <= motion || motion < 0) {
        return;
    }
    LH_Motion* slot = &m224.mData[motion].GetMotion_unk();
    *slot = *src;
    m354.mData[motion].fn_800A0A68(this, src);
}

int Model::fn_80097B34() {
    int n = 0;
    for (int i = 0; i < (int)m224.mSize; i++) {
        if (m224[i].GetMotion_unk().m08 != 0) {
            n++;
        }
    }
    return n;
}

int Model::vf20() {
    int busy = 0;
    for (int i = 0; i < (int)m224.mSize; i++) {
        if (m224[i].GetMotion_unk().fn_800A0448()) {
            busy = 1;
        }
    }
    return busy;
}

void Model::fn_80097C08(int track, int motion, float blend, int loop, int force, int arg5, float speed) {
    if (force != 0 || motion != mTracks[track].m00) {
        Track_unk& t = mTracks[track];
        t.m24 = t.m04;
        t.m28 = t.m08;
        t.m2C = t.m10;
        t.m00 = motion;
        if (motion >= 0 && motion < (int)m224.mSize && m224.mData[motion].GetMotion_unk().m08 != 0) {
            t.m04 = &m224.mData[motion].GetMotion_unk();
            t.m08 = 0.0f;
            t.m10 = blend;
            t.m18 = loop != 0;
            t.m14 = speed;
            t.m19 = arg5 != 0;
        } else {
            t.m04 = 0;
        }
    } else {
        mTracks[track].m18 = loop != 0;
    }
}

void Model::fn_80097CCC(int track, float blend) {
    Track_unk& t = mTracks[track];
    t.m24 = t.m04;
    t.m28 = t.m08;
    t.m2C = t.m10;
    if (track == 3) {
        t.m04 = 0;
        t.m10 = blend < t.m2C ? blend : t.m2C;
    } else {
        t.m00 = -1;
        t.m04 = 0;
        if (track >= 3) {
            t.m08 = 0.0f;
            t.m10 = blend;
            t.m18 = 0;
        }
    }
}

atn::LH_Motion* Model::fn_80097D40(int motion) {
    if (motion < 0 || motion >= (int)m224.mSize) {
        return 0;
    }
    LH_Motion* slot = &m224.mData[motion].GetMotion_unk();
    if (slot->m08 != 0) {
        return slot;
    }
    return 0;
}

float Model::fn_80097D7C(int track) {
    if (mTracks[track].m04 != 0) {
        return ((LH_Motion*)mTracks[track].m04)->fn_800A08D4();
    }
    return 0.0f;
}

// inferred: node index by name hash in the first LOD (the model reads its resource in every use); name invented
static inline int FindNodeOf_unk(ModelBase* model, unsigned int hash) {
    if (model->GetRes_unk() == 0) {
        return -1;
    }
    for (int i = 0; i < model->GetRes_unk()->m44; i++) {
        if (hash == model->GetRes_unk()->m48[i]->m14) {
            return i;
        }
    }
    return -1;
}

void Model::fn_80097D9C(Model* src) {
    for (int i = 0; i < ((Res_unk*)mLods[0].m08)->m44; i++) {
        int j = FindNodeOf_unk(src, GetRes_unk()->m48[i]->m14);
        if (j >= 0) {
            m21C[i] = src->m21C[j];
        }
    }
}

// inferred: words of a std::string (names invented); the destructor puts it below the path in the stack (0x58 and 0x64)
struct StringWords_unk {
    ~StringWords_unk() {}
    unsigned int mIsLong : 1;
    unsigned int mCap : 31;
    unsigned int mSize;
    char* mData;
};

// inferred: fn_8006B174 with its result as plain words (it returns a std::string through the same hidden pointer)
typedef StringWords_unk (*FileNameFn_unk)(const std::string& path);

// inferred: compares the start of a file name with a name and releases it (inlined in fn_80097E80); name invented.
// The original tests the long bit of the string once and keeps it in r16 across strncmp for the release
// (0x8009811C and 0x80098134, 0x800982B0 and 0x800982C8); ~basic_string always reads the bit again
static inline int CompareFile_unk(const StringWords_unk& file, const char* name) {
    unsigned long n = strlen(name);
    const char* start = name;
    bool isLong = file.mIsLong;
    int cmp = strncmp(!isLong ? (const char*)&file + 1 : file.mData, start, n);
    if (isLong) {
        ::operator delete(file.mData);
    }
    return cmp;
}

// inferred: the pose buffer of a track (name invented)
inline MotionPose_unk* PoseBuffer_unk(int i) {
    MotionPose_unk* p = &sNodePoses[i * 0x100];
    return p;
}

// inferred: updates the motion of the model: advances and samples every track into the shared pose buffer
// (one block of 0x100 nodes per track), blends the tracks by weight into the node poses, then the fading track
// 3, the node edits and the pose callback m35C. Models that are hidden only advance the tracks (fn_80098698).
// NONMATCHING: 95.39% - in the original the file name of the motion is built, then strlen(m3C8) is called and
// only then the data pointer of the string is selected (its is_long test is reused by the destructor, so the
// argument string dies after strncmp); MWCC selects the pointer before strlen in every form tried (one
// expression, c_str/data/operator[], helper by reference). Also one more saved register and the string pool
// offsets of "eye_L"/"eye_R" (pool order of the unit).
int Model::fn_80097E80(int advance) {
    if (mLods[0].m08 == 0) {
        return 0;
    }
    if ((mFlags & 0x40) == 0x40 && !mFlag6_unk) {
        fn_80098698();
        return 0;
    }
    unsigned int eyeL = fn_800DC6B4("eye_L");
    unsigned int eyeR = fn_800DC6B4("eye_R");
    if (mTracks[0].m04 != 0) {
        LH_Motion* motion;
        Track_unk* tracks;
        MotionPose_unk* pose;
        Res_unk* res;
        const int* remap;
        int i;
        tracks = mTracks;
        pose = &sNodePoses[0x300];
        float speed = lbl_8087EFA8->m3A4;
        float dt = m350 * speed;
        res = (Res_unk*)mLods[mMtx.m48].m08;
        remap = mLods[mMtx.m48].m10.mData;
        for (i = 0; i < m34C; i++) {
            Track_unk* t = &mTracks[i];
            motion = t->m04;
            if (motion == 0) {
                continue;
            }
            if (advance) {
                t->m10 += t->m14 * dt;
            }
            if (t->m10 > t->m1C) {
                t->m10 = t->m1C;
            }
            if (m34C == 1) {
                if (Abs_unk(t->m10 - 1.0f) < 1.1920929e-7f) {
                    pose = m21C.mData;
                }
                memset(pose, 0, m21C.mSize * sizeof(Node_unk));
                for (int j = 0; j < res->m44; j++) {
                    NodeRes_unk* joint = res->m48[j];
                    if (t->m19 == 0 && (joint->m14 == eyeL || joint->m14 == eyeR)) {
                        continue;
                    }
                    int index = (remap != 0) ? remap[joint->m18] : joint->m18;
                    int key = m354.mData[t->m00].mData[index];
                    if (key >= 0) {
                        motion->fn_800A05FC(&pose[index], key, m214.mData[index].m00, t->m08);
                    }
                }
                if (m3C0 >= 0) {
                    int cmp = CompareFile_unk(((FileNameFn_unk)fn_8006B174)(std::string(motion->fn_80473F18())), m3C8);
                    if (cmp != 0) {
                        pose[m3C0].mPos.y *= m3C4;
                    }
                }
            } else {
                MotionPose_unk* out = PoseBuffer_unk(i);
                if (t->m20 > 0.0f) {
                    memset(out, 0, m21C.mSize * sizeof(Node_unk));
                    for (int j = 0; j < res->m44; j++) {
                        NodeRes_unk* joint = res->m48[j];
                        int index = (remap != 0) ? remap[joint->m18] : joint->m18;
                        int key = m354.mData[t->m00].mData[index];
                        if (key >= 0) {
                            motion->fn_800A05FC(&out[index], key, m214.mData[index].m00, t->m08);
                        }
                    }
                }
                if (m3C0 >= 0) {
                    int cmp = CompareFile_unk(((FileNameFn_unk)fn_8006B174)(std::string(motion->fn_80473F18())), m3C8);
                    if (cmp != 0) {
                        out[m3C0].mPos.y *= m3C4;
                    }
                }
            }
            if (advance) {
                t->m08 += t->m0C * dt;
            }
            while (t->m18 && t->m08 >= motion->fn_800A08D4() && t->m0C > 0.0f) {
                t->m08 -= motion->fn_800A08D4();
            }
            while (t->m18 && t->m08 < 0.0f && t->m0C < 0.0f) {
                t->m08 += motion->fn_800A08D4();
            }
        }
        if (m34C != 1) {
            bool first = true;
            for (int k = 0; k < m34C; k++) {
                Track_unk* t = &tracks[k];
                if (t->m04 == 0 || t->m20 <= 0.0f) {
                    continue;
                }
                MotionPose_unk* src = &sNodePoses[k * 0x100];
                if (first) {
                    memcpy(pose, src, m21C.mSize * sizeof(Node_unk));
                    first = false;
                } else {
                    float w = t->m20 / (t->m20 + mTracks[k - 1].m20);
                    if (k == 1) {
                        fn_80098948(pose, m21C.mSize, sNodePoses, src, w);
                    } else {
                        fn_80098948(pose, m21C.mSize, pose, src, w);
                    }
                }
            }
        }
        if (Abs_unk(mTracks[0].m10 - 1.0f) < 1.1920929e-7f) {
            if (m34C != 1) {
                memcpy(m21C.mData, pose, m21C.mSize * sizeof(Node_unk));
            }
        } else {
            fn_80098948(m21C.mData, m21C.mSize, m21C.mData, pose, mTracks[0].m10);
        }
    }
    fn_80098DD8(advance);
    fn_800991D0(advance);
    if (m35C) {
        MotionBuffer* buffer = (MotionBuffer*)m21C.mData;
        m35C(buffer, GetRes_unk()->m44);
    }
    return 1;
}

// inferred: advances the motion tracks without sampling them (models that are not drawn); track 3 is the
// fading one, tracks 4 and 5 only loop forwards
void Model::fn_80098698() {
    LH_Motion* motion;
    float speed = lbl_8087EFA8->m3A4;
    float dt = m350 * speed;
    for (int i = 0; i < m34C; i++) {
        Track_unk* t = &mTracks[i];
        motion = t->m04;
        if (motion != 0) {
            t->m10 += t->m14 * dt;
            if (t->m10 > t->m1C) {
                t->m10 = t->m1C;
            }
            t->m08 += t->m0C * dt;
            if (t->m18 && t->m08 >= motion->fn_800A08D4() && t->m0C > 0.0f) {
                t->m08 -= motion->fn_800A08D4();
            }
            if (t->m18 && t->m08 < 0.0f && t->m0C < 0.0f) {
                t->m08 += motion->fn_800A08D4();
            }
        }
    }
    if (mTracks[3].m04 != 0 || mTracks[3].m24 != 0) {
        LH_Motion* motion = (mTracks[3].m04 != 0) ? mTracks[3].m04 : mTracks[3].m24;
        if (mTracks[3].m04 == 0) {
            mTracks[3].m10 -= mTracks[3].m14 * dt;
            if (mTracks[3].m10 <= 0.0f) {
                mTracks[3].m10 = 0.0f;
                mTracks[3].m24 = 0;
                mTracks[3].m00 = -1;
            }
        } else {
            mTracks[3].m10 += mTracks[3].m14 * dt;
        }
        if (mTracks[3].m10 > mTracks[3].m1C) {
            mTracks[3].m10 = mTracks[3].m1C;
        }
        mTracks[3].m08 += mTracks[3].m0C * dt;
        if (mTracks[3].m18 && mTracks[3].m08 >= motion->fn_800A08D4()) {
            mTracks[3].m08 -= motion->fn_800A08D4();
        }
    }
    for (int i = 4; i <= 5; i++) {
        Track_unk* t = &mTracks[i];
        LH_Motion* motion = t->m04;
        if (motion != 0) {
            t->m10 += t->m14 * dt;
            if (t->m10 > t->m1C) {
                t->m10 = t->m1C;
            }
            t->m08 += t->m0C * dt;
            if (t->m18 && t->m08 >= motion->fn_800A08D4()) {
                t->m08 -= motion->fn_800A08D4();
            }
        }
    }
}
} // namespace atn

// inferred: blends n node poses: out = a * (1 - t) + b * t for the parts set in both (slerp for the
// rotation); a part set in only one of them is copied, a part set in none is reset
extern "C" void fn_80098948(MotionPose_unk* out, unsigned int n, const MotionPose_unk* a, const MotionPose_unk* b, float t) {
    float s = 1.0f - t;
    for (unsigned int i = 0; i < n; i++) {
        if (a->m00 & 1) {
            if (b->m00 & 1) {
                if (atn::Abs_unk(t) < 1.1920929e-7f) {
                    out->mPos = a->mPos;
                } else if (1.0f == t) {
                    out->mPos = b->mPos;
                } else {
                    out->mPos.x = a->mPos.x * s + b->mPos.x * t;
                    out->mPos.y = a->mPos.y * s + b->mPos.y * t;
                    out->mPos.z = a->mPos.z * s + b->mPos.z * t;
                }
            } else {
                out->mPos = a->mPos;
            }
        } else if (b->m00 & 1) {
            out->mPos = b->mPos;
        } else {
            out->mPos.x = 0.0f;
            out->mPos.y = 0.0f;
            out->mPos.z = 0.0f;
        }
        if (a->m00 & 2) {
            if (b->m00 & 2) {
                if (atn::Abs_unk(t) < 1.1920929e-7f) {
                    out->m10 = a->m10;
                } else if (1.0f == t) {
                    out->m10 = b->m10;
                } else {
                    atn::Quaternion_unk q;
                    C_QUATSlerp(&a->m10, &b->m10, &q, t);
                    out->m10 = q;
                }
            } else {
                out->m10 = a->m10;
            }
        } else if (b->m00 & 2) {
            out->m10 = b->m10;
        } else {
            out->m10.x = 0.0f;
            out->m10.y = 0.0f;
            out->m10.z = 0.0f;
            out->m10.w = 1.0f;
        }
        if (a->m00 & 4) {
            if (b->m00 & 4) {
                if (atn::Abs_unk(t) < 1.1920929e-7f) {
                    out->mScale = a->mScale;
                } else if (1.0f == t) {
                    out->mScale = b->mScale;
                } else {
                    out->mScale.x = a->mScale.x * s + b->mScale.x * t;
                    out->mScale.y = a->mScale.y * s + b->mScale.y * t;
                    out->mScale.z = a->mScale.z * s + b->mScale.z * t;
                }
            } else {
                out->mScale = a->mScale;
            }
        } else if (b->m00 & 4) {
            out->mScale = b->mScale;
        } else {
            out->mScale.x = 1.0f;
            out->mScale.y = 1.0f;
            out->mScale.z = 1.0f;
        }
        out->m00 = a->m00 | b->m00;
        a++;
        b++;
        out++;
    }
}

namespace atn {

// inferred: samples the motion of a track on the node and its children (and its next siblings when
// `siblings`); without `replace` the sample is blended into the current pose with the track weight
void Model::fn_80098C90(int node, int siblings, int replace, Res_unk* res, Track_unk* track, const int* remap) {
    MotionPose_unk pose;
    while (node >= 0) {
        NodeRes_unk* joint = res->m48[node];
        int index = (remap != 0) ? remap[joint->m18] : joint->m18;
        int key = m354.mData[track->m00].mData[index];
        if (key >= 0) {
            if (replace) {
                track->m04->fn_800A05FC(&m21C.mData[index], key, m214.mData[index].m00, track->m08);
            } else {
                track->m04->fn_800A05FC(&pose, key, m214.mData[index].m00, track->m08);
                fn_80098948(&m21C.mData[index], 1, &m21C.mData[index], &pose, track->m10);
            }
        }
        if (joint->m20 >= 0) {
            fn_80098C90(joint->m20, 1, replace, res, track, remap);
        }
        if (!siblings) {
            break;
        }
        node = joint->m24;
    }
}

// inferred: remap table of a level of detail (name invented; read through an inline, Val_unk probe)
static inline const int* RemapOf_unk(const atn::ModelLod_unk& lod) { return lod.m10.mData; }

// inferred: samples the fading track 3 from the "spine" node (an upper body motion); while it fades out
// the previous motion is sampled
// inferred: the remap read through RemapOf_unk (registers) and the pool order of patch mixto2-20261120 qM
void Model::fn_80098DD8(int advance) {
    Track_unk* t = &mTracks[3];
    Res_unk* res;
    LH_Motion* motion;
    bool fading;
    const int* remap;
    if (t->m04 == 0 && t->m24 == 0) {
        return;
    }
    res = (Res_unk*)mLods[mMtx.m48].m08;
    remap = RemapOf_unk(mLods[mMtx.m48]);
    motion = (t->m04 != 0) ? t->m04 : t->m24;
    float speed = lbl_8087EFA8->m3A4;
    float dt = m350 * speed;
    fading = false;
    if (t->m04 == 0) {
        if (advance) {
            t->m10 -= t->m14;
        }
        if (t->m10 <= 0.0f) {
            t->m10 = 0.0f;
            t->m24 = 0;
            t->m00 = -1;
            return;
        }
        fading = true;
    } else if (advance) {
        t->m10 += t->m14;
    }
    if (t->m10 > t->m1C) {
        t->m10 = t->m1C;
    }
    if (fading) {
        t->m04 = t->m24;
    }
    int node = FindNodeIn_unk(this, fn_800DC6B4("spine"), mMtx.m48);
    fn_80098C90(node, 0, Abs_unk(t->m10 - 1.0f) < 1.1920929e-7f, res, t, remap);
    if (fading) {
        t->m04 = 0;
    }
    if (advance) {
        t->m08 += t->m0C * dt;
    }
    if (t->m18 && t->m08 >= motion->fn_800A08D4()) {
        t->m08 -= motion->fn_800A08D4();
    }
}
} // namespace atn

// inferred: stores a rotation in a pose (registers of fn_800991D0)
inline void SetRot_unk(MotionPose_unk* pose, const atn::Quaternion_unk& rot) { pose->m10 = rot; }

// inferred: completes a pose with the bind pose of the joint (the parts the motion did not set)
extern "C" void fn_80099010(MotionPose_unk* pose, const ModelJoint_unk* joint) {
    if ((pose->m00 & 1) != 1) {
        pose->mPos = joint->GetTrans_unk();
        pose->m00 |= 1;
    }
    if ((pose->m00 & 2) != 2) {
        SetRot_unk(pose, EulerToQuat_unk(joint->GetRot_unk()));
        pose->m00 |= 2;
    }
    if ((pose->m00 & 4) != 4) {
        pose->mScale = joint->GetScale_unk();
        pose->m00 |= 4;
    }
}

// inferred: samples the additive tracks 4 and 5 (after the main tracks and the fading track 3): with full weight
// the motion replaces the node poses, else it is blended in with the track weight m10 (and the previous motion
// m24 with its weight m2C while it fades out); the parts the motion does not set come from the bind pose of the
// joint (fn_80099010). After track 4 the node pose callback m370 runs.
namespace atn {
void Model::fn_800991D0(int advance) {
    Node_unk* out;
    const int* remap;
    ModelBase::Res_unk* res = (ModelBase::Res_unk*)mLods[mMtx.m48].m08;
    remap = mLods[mMtx.m48].m10.mData;
    MotionPose_unk pose;
    MotionPose_unk prev;
    float speed = lbl_8087EFA8->m3A4;
    float dt = m350 * speed;
    for (int i = 4; i <= 5; i++) {
        Model::Track_unk* t = &mTracks[i];
        LH_Motion* motion = t->m04;
        if (motion != 0) {
            if (advance) {
                t->m10 += t->m14;
            }
            if (t->m10 > t->m1C) {
                t->m10 = t->m1C;
            }
            if (advance) {
                t->m2C -= t->m14;
            }
            if (t->m2C < 0.0f) {
                t->m2C = 0.0f;
                t->m24 = 0;
            }
            bool full = Abs_unk(t->m10 - 1.0f) < 1.1920929e-7f;
            for (int j = 0; j < res->m44; j++) {
                ModelBase::NodeRes_unk* joint = res->m48[j];
                int index = (remap != 0) ? remap[joint->m18] : joint->m18;
                if (full) {
                    motion->fn_800A0548(&m21C.mData[index], joint->m14, m214.mData[index].m00, t->m08);
                    continue;
                }
                pose.m00 = 0;
                if (motion->fn_800A0548(&pose, joint->m14, m214.mData[index].m00, t->m08) == 0) {
                    continue;
                }
                out = &m21C.mData[index];
                fn_80099010(out, joint);
                fn_80099010(&pose, joint);
                if (t->m24 != 0 && t->m2C > 0.0f) {
                    prev.m00 = 0;
                    if (t->m24->fn_800A0548(&prev, joint->m14, m214.mData[index].m00, t->m28) != 0) {
                        fn_80099010(&prev, joint);
                        fn_80098948(&m21C.mData[index], 1, &m21C.mData[index], &prev, t->m2C);
                    }
                }
                fn_80098948(&m21C.mData[index], 1, &m21C.mData[index], &pose, t->m10);
            }
            if (advance) {
                t->m08 += t->m0C * dt;
            }
            if (t->m18 && t->m08 >= motion->fn_800A08D4()) {
                t->m08 -= motion->fn_800A08D4();
            }
        } else if (t->m24 != 0) {
            if (advance) {
                t->m2C -= t->m14;
            }
            if (t->m2C < 0.0f) {
                t->m2C = 0.0f;
                t->m24 = 0;
                continue;
            }
            for (int j = 0; j < res->m44; j++) {
                ModelBase::NodeRes_unk* joint = res->m48[j];
                int index = (remap != 0) ? remap[joint->m18] : joint->m18;
                pose.m00 = 0;
                if (t->m24->fn_800A0548(&pose, joint->m14, m214.mData[index].m00, t->m28) == 0) {
                    continue;
                }
                out = &m21C.mData[index];
                fn_80099010(out, joint);
                fn_80099010(&pose, joint);
                fn_80098948(&m21C.mData[index], 1, &m21C.mData[index], &pose, t->m2C);
            }
        }
        if (i == 4 && m370) {
            MotionBuffer* buffer = (MotionBuffer*)m21C.mData;
            m370(buffer, GetRes_unk()->m44);
        }
    }
}
} // namespace atn

namespace atn {

void Model::fn_80099E9C(const char* node, const char* name, float value) {
    m3C0 = FindNode_unk(this, fn_800DC6B4(node), 0);
    m3C4 = value;
    if (name != m3C8) {
        memcpy(m3C8, name, strlen(name) + 1);
    }
}

int ModelBase::GetRenderType_unk() {
    return 0;
}
} // namespace atn

// inferred: skin matrices of the two-joint weights: out[i] = mats[w.mIndex0] * w.mWeight0 +
// mats[w.mIndex1] * w.mWeight1 (paired singles on the locked cache; asm approved for this function)
extern "C" asm void fn_80099F74(register const SkinWeight2_unk* w, register const atn::Matrix3x4* mats,
                     register atn::Matrix3x4* out, register int n) {
    nofralloc
    mtctr r6
    subi r5, r5, 0x8
L_80099F7C:
    lwz r7, 0x4(r3)
    lwz r8, 0xc(r3)
    lfs f0, 0x8(r3)
    lfs f1, 0x10(r3)
    mulli r7, r7, 0x30
    mulli r8, r8, 0x30
    psq_lux f2, r7, r4, 0, 0
    psq_lu f3, 0x8(r7), 0, 0
    psq_lu f4, 0x8(r7), 0, 0
    psq_lu f5, 0x8(r7), 0, 0
    psq_lu f6, 0x8(r7), 0, 0
    psq_lu f7, 0x8(r7), 0, 0
    psq_lux f8, r8, r4, 0, 0
    psq_lu f9, 0x8(r8), 0, 0
    psq_lu f10, 0x8(r8), 0, 0
    psq_lu f11, 0x8(r8), 0, 0
    psq_lu f12, 0x8(r8), 0, 0
    psq_lu f13, 0x8(r8), 0, 0
    ps_muls0 f2, f2, f0
    ps_muls0 f3, f3, f0
    ps_muls0 f4, f4, f0
    ps_muls0 f5, f5, f0
    ps_muls0 f6, f6, f0
    ps_muls0 f7, f7, f0
    ps_madds0 f2, f8, f1, f2
    ps_madds0 f3, f9, f1, f3
    ps_madds0 f4, f10, f1, f4
    ps_madds0 f5, f11, f1, f5
    ps_madds0 f6, f12, f1, f6
    ps_madds0 f7, f13, f1, f7
    psq_stu f2, 0x8(r5), 0, 0
    psq_stu f3, 0x8(r5), 0, 0
    psq_stu f4, 0x8(r5), 0, 0
    psq_stu f5, 0x8(r5), 0, 0
    psq_stu f6, 0x8(r5), 0, 0
    psq_stu f7, 0x8(r5), 0, 0
    addi r3, r3, 0x14
    bdnz L_80099F7C
    blr
}

// inferred: same with three joints (SkinWeight3_unk, 0x1C bytes; asm approved for this function)
extern "C" asm void fn_8009A018(register const SkinWeight3_unk* w, register const atn::Matrix3x4* mats,
                     register atn::Matrix3x4* out, register int n) {
    nofralloc
    mtctr r6
    subi r5, r5, 0x8
L_8009A020:
    lwz r7, 0x4(r3)
    lwz r8, 0xc(r3)
    lfs f0, 0x8(r3)
    lfs f1, 0x10(r3)
    mulli r7, r7, 0x30
    mulli r8, r8, 0x30
    psq_lux f2, r7, r4, 0, 0
    psq_lu f3, 0x8(r7), 0, 0
    psq_lu f4, 0x8(r7), 0, 0
    psq_lu f5, 0x8(r7), 0, 0
    psq_lu f6, 0x8(r7), 0, 0
    psq_lu f7, 0x8(r7), 0, 0
    psq_lux f8, r8, r4, 0, 0
    psq_lu f9, 0x8(r8), 0, 0
    psq_lu f10, 0x8(r8), 0, 0
    psq_lu f11, 0x8(r8), 0, 0
    psq_lu f12, 0x8(r8), 0, 0
    psq_lu f13, 0x8(r8), 0, 0
    ps_muls0 f2, f2, f0
    ps_muls0 f3, f3, f0
    ps_muls0 f4, f4, f0
    ps_muls0 f5, f5, f0
    ps_muls0 f6, f6, f0
    ps_muls0 f7, f7, f0
    ps_madds0 f2, f8, f1, f2
    ps_madds0 f3, f9, f1, f3
    ps_madds0 f4, f10, f1, f4
    ps_madds0 f5, f11, f1, f5
    ps_madds0 f6, f12, f1, f6
    ps_madds0 f7, f13, f1, f7
    lwz r8, 0x14(r3)
    lfs f1, 0x18(r3)
    mulli r8, r8, 0x30
    psq_lux f8, r8, r4, 0, 0
    psq_lu f9, 0x8(r8), 0, 0
    psq_lu f10, 0x8(r8), 0, 0
    psq_lu f11, 0x8(r8), 0, 0
    psq_lu f12, 0x8(r8), 0, 0
    psq_lu f13, 0x8(r8), 0, 0
    ps_madds0 f2, f8, f1, f2
    ps_madds0 f3, f9, f1, f3
    ps_madds0 f4, f10, f1, f4
    ps_madds0 f5, f11, f1, f5
    ps_madds0 f6, f12, f1, f6
    ps_madds0 f7, f13, f1, f7
    psq_stu f2, 0x8(r5), 0, 0
    psq_stu f3, 0x8(r5), 0, 0
    psq_stu f4, 0x8(r5), 0, 0
    psq_stu f5, 0x8(r5), 0, 0
    psq_stu f6, 0x8(r5), 0, 0
    psq_stu f7, 0x8(r5), 0, 0
    addi r3, r3, 0x1c
    bdnz L_8009A020
    blr
}

// inferred: skin matrices of the two-joint weights, streamed through the locked cache
// inferred: the block pointer is declared before the loop (registers of the queue count and the block)
extern "C" void fn_8009A0F8(atn::Matrix3x4* out, const atn::Matrix3x4* mats, const SkinWeight2_unk* w, int n) {
    if (n == 0) {
        return;
    }
    LCStream_unk<SkinWeight2_unk> stream(w, n);
    int first;
    first = (n >= 32) ? 32 : n;
    if (first != 0) {
        stream.Load_unk(first);
    }
    SkinWeight2_unk* cur;
    unsigned long pending = 0;
    do {
        int count = (n > 32) ? 32 : n;
        cur = stream.mBuf[stream.mIndex] + stream.mOffset[stream.mIndex];
        stream.mIndex = (stream.mIndex + 1) % 2;
        unsigned long loads;
        int next = (stream.mCount >= 32) ? 32 : stream.mCount;
        if (next != 0) {
            loads = stream.Load_unk(next);
        } else {
            loads = 0;
        }
        LCQueueWait(pending + loads);
        pending = 0;
        fn_80099F74(cur, mats, out, count);
        out += count;
        n -= count;
    } while (n > 0);
}

// inferred: same with three joints; the output pointer is advanced
extern "C" void fn_8009A2C0(atn::Matrix3x4** out, const atn::Matrix3x4* mats, const SkinWeight3_unk* w, int n) {
    if (n == 0) {
        return;
    }
    int first;
    LCStream_unk<SkinWeight3_unk> stream(w, n);
    first = (n >= 32) ? 32 : n;
    if (first != 0) {
        stream.Load_unk(first);
    }
    SkinWeight3_unk* cur;
    unsigned long pending = 0;
    do {
        int count = (n > 32) ? 32 : n;
        cur = stream.mBuf[stream.mIndex] + stream.mOffset[stream.mIndex];
        stream.mIndex = (stream.mIndex + 1) % 2;
        int next = (stream.mCount >= 32) ? 32 : stream.mCount;
        unsigned long loads;
        if (next != 0) {
            loads = stream.Load_unk(next);
        } else {
            loads = 0;
        }
        LCQueueWait(pending + loads);
        pending = 0;
        fn_8009A018(cur, mats, *out, count);
        *out += count;
        n -= count;
    } while (n > 0);
}

extern "C" void fn_8009A490(Mtx* out, const Mtx* a, const Mtx* b, int n, const Mtx root) {
    const Mtx* pa = a;
    const Mtx* pb = b;
    while (n != 0) {
        PSMTXConcat(*pb, *pa, *out);
        PSMTXConcat(root, *out, *out);
        out++;
        n--;
        pa++;
        pb++;
    }
}

// inferred: out[i] = root * mats[index[i]] * a[i]
extern "C" void fn_8009A504(Mtx* out, const Mtx* a, const Mtx* mats, const int* index, int n, const Mtx root) {
    const int* p = index;
    const Mtx* pa = a;
    while (n != 0) {
        PSMTXConcat(mats[*p], *pa, *out);
        PSMTXConcat(root, *out, *out);
        out++;
        pa++;
        p++;
        n--;
    }
}

__declspec(noinline) void ModelPose_unk::fn_8009A584(const atn::Matrix3x4& root) {
    if (m00->m44 > 0) {
        fn_8009A5CC(0, &root, 0);
    }
}

__declspec(noinline) void ModelPose_unk::fn_8009A5A8(const atn::Matrix3x4& root, const atn::MotionBuffer* motion) {
    if (m00->m44 > 0) {
        fn_8009ADA4(0, motion, &root, 0);
    }
}

// inferred: the last strings of the pool of the original (after "spine") are the range checks of std::map
// and std::string instantiations that the linker removes; written as one function without callers. Name and
// body invented.
void ModelLengthErrors_unk(unsigned int n, unsigned int max) {
    if (n > max) {
        __msl_error("tree::insert length error");
    }
    if (n > max - 1) {
        __msl_error("basic_string::reserve length_error");
    }
    if (n > max - 2) {
        __msl_error("basic_string: length_error");
    }
}

#include "std/vector_string.h"

// inferred: the last object of .data of the original (0x80778910) is the literal of std::vector<std::string>::__allocate
// and no function left in the unit uses it: the linker removed its user. Name and body invented.
void ModelNames_unk(std::vector<std::string>& names, const std::string& name) {
    names.push_back(name);
}
