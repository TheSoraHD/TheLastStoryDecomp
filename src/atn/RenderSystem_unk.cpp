#include "atn/GXDecl.h"
#include "atn/MemoryManager.h"
#include "atn/Camera_unk.h"
#include "atn/Light_unk.h"
#include "atn/Layer3D.h"
#include "atn/Layer2DBlur.h"
#include "atn/LayerPost3D.h"
#include "atn/LayerPostFx.h"
#include "atn/LayerReflect.h"
#include "atn/LayerShadow.h"
#include "atn/Memory.h"
#include "atn/Array_unk.h"
#include "atn/GraphicsDevice.h"

extern "C" atn::GraphicsDevice_unk* lbl_8087EEE0; // inferred: graphics device
#include "atn/Sphere.h"
#include "atn/Texture_unk.h"
#include "math/Vec.h"
#include "std/vector.h"
#include "algorithm"
#include <boost/function.hpp>
#include <new>
#include "atn/DrawHelper.h"
#include "atn/RenderManager.h"
#include "atn/Scene.h"


#include "atn/MemoryMode_unk.h"
#include "atn/Material_unk.h"
#include "atn/Light_unk.h"
#include "std/vector_object_cap_unk.h"
namespace std {
// inferred: push_back of elements with their own copy (std/vector_object_cap_unk.h, as in Event/Manager)
template <>
inline void vector<atn::Light>::__push_unk(size_type, const atn::Light& x) {
    __vec_object_cap_unk<atn::Light>::__push_unk(*this, x);
}
} // namespace std
#include "atn/SceneAddLight_unk.h"
#include "atn/PostFxManager.h"

extern "C" unsigned int GXGetTexBufferSize(unsigned short width, unsigned short height, unsigned int format,
                                             unsigned char mipmap, unsigned char maxLod);
extern "C" void DCFlushRange(void* address, unsigned long size);
// inferred: .sdata of this unit, values of the original (the zero stays in .sdata with explicit_zero_data)
#pragma push
#pragma explicit_zero_data on
extern "C" int lbl_8087D8F8 = 0;
#pragma pop
extern "C" int lbl_8087D8FC = 255;
extern "C" float lbl_8087D81C;
extern "C" atn::Scene* lbl_8087EFB8; // inferred: default scene
extern "C" unsigned char lbl_8087EFB0; // inferred: z pre-pass active (set by LayerShadow/Layer3D)
// inferred: .sbss of this unit (0x8087EFB0-0x8087EFC0): the z pre-pass flag, the render manager and the
// default scene
unsigned char lbl_8087EFB0;
atn::RenderManager* atn::RenderManager::instance_;
atn::Scene* lbl_8087EFB8;
#include "atn/RenderSetting_unk.h"

extern "C" atn::RenderConfig* lbl_8087EFA8; // render settings
namespace atn {
class PostFxManager;
}
extern "C" atn::PostFxManager* lbl_8087EF8C;

extern "C" void GXSetTexCopySrc(unsigned short left, unsigned short top, unsigned short width,
                                  unsigned short height);
extern "C" void GXSetTexCopyDst(unsigned short width, unsigned short height, int format, unsigned char mipmap);
extern "C" void GXCopyTex(void* dest, unsigned char clear);
extern "C" void GXPixModeSync();
extern "C" void GXSetFog(int type, float start, float end, float nearZ, float farZ, void* color);
extern "C" void GXGetViewportv(float viewport[6]);
extern "C" void GXProject(float x, float y, float z, const float matrix[3][4], const float projection[7],
                            const float viewport[6], float* screenX, float* screenY, float* screenZ);
extern "C" void fn_800D5F68(Mtx out, int mode, int a, int b, const atn::Sphere* bounds); // inferred: as atn/TextureDraw_unk.cpp
extern "C" void fn_8009DE60(void* batch, float bias);
extern "C" void fn_8007A4CC__13LightList_unkFv(void* lights);
extern "C" void LCEnable();
extern "C" void LCDisable();
extern "C" void fn_800B95C4();
extern "C" int SCGetProgressiveMode();
extern "C" unsigned int VIGetDTVStatus();
extern "C" void* memset(void* dest, int value, unsigned long size);
void operator delete[](void* ptr);
#include "atn/LayerOcclusionCPU.h"
// inferred: draw order of the pass lists (std::sort comparator of fn_800BDBC8): higher mOrder first, then
// by address
struct RenderEntryLess_unk {
    bool operator()(const atn::RenderEntry_unk* x, const atn::RenderEntry_unk* y) const {
        return x->mOrder > y->mOrder || (x->mOrder == y->mOrder && x < y);
    }
};
template <class T, class Compare>
void Sort_unk(T* first, T* last, Compare comp);


void fn_800C5644();
extern "C" void fn_8007A100();
extern "C" int lbl_8087D72C;
extern "C" int lbl_8087D728;
extern "C" void* memcpy(void* dst, const void* src, unsigned long size);

namespace atn {

class Scene;
} // namespace atn

extern "C" void fn_800C0AA4(unsigned char* data, unsigned int width, unsigned int height, unsigned int xShift,
                            unsigned int yShift, unsigned int elementSize, unsigned int rowStride,
                            unsigned char* scratch);
extern "C" void fn_800C0BF8(unsigned char* data, unsigned int width, unsigned int height, unsigned int xShift,
                            unsigned int yShift, unsigned int elementSize, unsigned int rowStride,
                            unsigned char* scratch);
extern "C" int fn_800C0D4C(unsigned char* image, unsigned int format, unsigned int width, unsigned int height);
extern "C" int fn_800C0FBC(unsigned char* image, unsigned int format, unsigned int width, unsigned int height);


extern "C" void* memset(void* dest, int value, unsigned long size);
extern "C" void fn_800BEDA8(int shift, const DrawSortKey_unk* in, DrawSortKey_unk* out, unsigned int count);

extern "C" void GXClearVtxDesc();
extern "C" void GXSetVtxDesc(int attr, int type);
extern "C" void GXSetVtxAttrFmt(int fmt, int attr, int count, int type, unsigned char frac);
extern "C" void C_MTXOrtho(float matrix[4][4], float top, float bottom, float left, float right, float nearZ,
                             float farZ);
extern "C" void GXSetProjection(const float matrix[4][4], int type);
extern "C" void PSMTXIdentity(float matrix[3][4]);
extern "C" void GXLoadPosMtxImm(const float matrix[3][4], unsigned int id);
extern "C" void GXSetCurrentMtx(unsigned int id);
extern "C" void GXBegin(int type, int format, unsigned short count);
extern "C" unsigned int __cvt_fp2unsigned(float value);



struct RenderQueueEntry_unk {
    void* render;
    float order;
    RenderQueueEntry_unk* next;
};

struct RenderSystemPassTables_unk {
    void* active[20];
    RenderQueueEntry_unk* heads[20];
    unsigned int counts[20];
};
extern "C" void fn_800BC798();

namespace atn {
}

// inferred: clamp with the bounds passed by reference (each bound is read twice; name invented)
static inline int ClampRef_unk(int value, const int& lo, const int& hi) {
    return value < lo ? lo : (value > hi ? hi : value);
}

void atn::RenderManager::fn_800BC468(GXTexObj* tex) {
    // inferred: 256x1 I8 ramp texture (4 rows of each 8x4 tile written)
    unsigned char* image;
    unsigned int size = GXGetTexBufferSize(256, 1, 1, 0, 0);
    if (m550 == 0) {
        image = (unsigned char*)atn::MemoryManager::Instance()->AllocFromMem2(size, 0x20, (MemoryTag)6, "", "", 0,
                                                                            0);
    } else {
        image = (unsigned char*)m550;
    }

    for (int i = 0; i < 256; ++i) {
        int row = (i >> 3) * 32;
        int col = i & 7;
        int value = (i - 128) * 4;
        unsigned char c = ClampRef_unk(value, lbl_8087D8F8, lbl_8087D8FC);
        image[row + col] = c;
        image[row + col + 8] = c;
        image[row + col + 16] = c;
        image[row + col + 24] = c;
    }

    GXInitTexObj(tex, image, 256, 1, 1, 0, 1, 0);
    GXInitTexObjLOD(tex, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    DCFlushRange(image, size);
}

// inferred: clamp to 0..0xFFFF
static inline int ClampU16_unk(int value) {
    if (value < 0) {
        value = 0;
    }
    if (value > 0xFFFF) {
        value = 0xFFFF;
    }
    return value;
}
void atn::RenderManager::fn_800BC618(GXTexObj* texture, int offset) {
    unsigned short* remap;
    unsigned int size;
    size = GXGetTexBufferSize(256, 256, 3, 0, 0);
    remap = (unsigned short*)m52C;
    if (remap == 0) {
        remap = (unsigned short*)atn::MemoryManager::Instance()->AllocFromMem2(size, 0x20, (MemoryTag)6,
                                               "",
                                               "", 0, 0);
    }
    // inferred: 256x256 halfword remap table, with each source value clamped to 16 bits.
    for (unsigned int i = 0; i < 0x10000; ++i) {
        int value = (int)i + offset;
        value = ClampU16_unk(value);
        unsigned int index0 = ((unsigned int)value & 3) << 2;
        unsigned int index1 = (((unsigned int)value >> 2) & 0x3F) << 10;
        unsigned int index2 = (((unsigned int)value >> 10) & 0x3F) << 4;
        unsigned int index3 = ((unsigned int)value >> 8) & 3;
        unsigned int index = (index0 + index1) + (index2 + index3);
        remap[index] = (unsigned short)i;
    }
    GXInitTexObj(texture, remap, 256, 256, 3, 0, 1, 0);
    GXInitTexObjLOD(texture, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    DCFlushRange(remap, size);
    m52C = remap;
}

extern "C" void fn_800BC798() {
    fn_800B95C4();
    unsigned char progressiveMode = (unsigned char)SCGetProgressiveMode();
    if (progressiveMode == 1 && VIGetDTVStatus() == 1) {
        lbl_8087EFA8->m3B0[0] = 6;
        lbl_8087EFA8->m3B0[1] = 8;
        lbl_8087EFA8->m3B0[2] = 10;
        lbl_8087EFA8->m3B0[3] = 16;
        lbl_8087EFA8->m3B0[4] = 10;
        lbl_8087EFA8->m3B0[5] = 8;
        lbl_8087EFA8->m3B0[6] = 6;
        lbl_8087EFA8->m3AC = 0;
    } else {
        lbl_8087EFA8->m3AC = 1;
    }

    if (atn::RenderManager::instance_ == 0) {
        atn::RenderManager::instance_ = new ((MemoryTag)6, "", "", 0) atn::RenderManager();
    }
}

// inferred: sort key of a command (weak copy fn_800BC438 at the end of atn/RenderSetting_unk, called by
// atn/ModelDraw_unk; inlined here): 6 low bits of m04, bits 4-26 of the material and its sort mode on top
inline void DrawCmd_unk::SetSortKey_unk() {
    m00 = ((((unsigned int)m08 >> 4) & 0x7FFFFF) << 6) | (m04 & 0x3F);
    if (m08 != 0) {
        m00 |= m08->m44 << 28;
    }
}

// inferred: the commands of mCmds are built with the default color and callback as temporaries and
// their sort key (0x800BC874)
inline DrawCmd_unk::DrawCmd_unk(unsigned int flags = 0, Material_unk* mat = 0, DrawMesh_unk* mesh = 0,
                                Mtx* mtx = 0, atn::Scene* lens = 0, void* vtx = 0, DrawArray_unk* arrays = 0,
                                DrawColor_unk color = DrawColor_unk(1.0f, 1.0f, 1.0f, 1.0f), void* m34 = 0,
                                void* m38 = &lbl_8087D81C, ModelCallback_unk cb = ModelCallback_unk())
    : m04(flags), m08(mat), m0C(mesh), m10(lens), m14(mtx), m18(vtx), m1C(arrays), m20(0), m24(color), m34(m34),
      m38(m38), mFunc1(cb.mFunc1), mFunc2(cb.mFunc2), mArg1(cb.mArg1),
      mArg2(cb.mArg2) {
    SetSortKey_unk();
}

// inferred: defined here so that atn/Layer3D.h keeps the @N labels of its users
inline atn::Layer3D::Layer3D(const char* name, int arg0C, int arg10, int arg14)
    : IRenderLayer(name, arg0C, arg10), m14(arg14), m18(0) {}

atn::RenderManager::RenderManager()
    : mQueueBuffer(0), mQueueCapacity(0), mQueueUsed(0), m0FC(0.0f, 0.0f), mCamera(0, 0), m2F8(-1),
      mMapHitArg(0), mShadowCamera(0, 0), m52C(0), m550(0), m554(0), m558(0, 0), m890(0), m894(0), m898(150.0f),
      m89C(500.0f), m8A0(0.5f), m8A4(0.5f), m8A8(0.5f), m8AC(1.0f),
      m8B0(boost::function<void(void*)>(), 0), m8C8(boost::function<void(void*)>(), 0),
      m8E0(boost::function<void(void*)>(), 0), m8F8(boost::function<void(void*)>(), 0), mResolveCount(0), m54960(0),
      m54964(0) {
    // inferred: initialize render cameras, callbacks, the default scene, and its render layers.
    memset(mPassHeads, 0, sizeof(mPassHeads));
    memset(mPassCounts, 0, sizeof(mPassCounts));
    memset(mLayers, 0, sizeof(mLayers));
    // inferred: empty asserts (the original has all its candidates inlined: it needs about 12 more statements of its
    // own to fit in the inlining budget)
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    atn::Scene* scene = new ((MemoryTag)6, "", "", 0) atn::Scene();
    lbl_8087EFB8 = scene;
    mScene = scene;
    Light_unk light;
    atn::Vector3 direction;
    direction = atn::Vector3(-2.0f, -3.0f, 4.0f);
    direction.Normalize_unk();
    light.fn_800790D0(direction, LightColor_unk(1.0f, 1.0f, 1.0f, 1.0f));
    scene = mScene;
    scene->AddLight_unk(light);

    atn::MindowsFolder* menuGroup = lbl_8087EFA8->m04C->fn_8008937C("Reflection");
    mScene->fn_800C2E30(menuGroup);

    menuGroup = lbl_8087EFA8->m04C->fn_8008937C("Fog");
    menuGroup->fn_800874C8("Fog Mode", &mScene->mFog.mMode, 0, 6, 1, 0, 0);
    menuGroup->fn_8008771C("Fog Start", &mScene->mFog.mStart, 0.0f, 10000.0f, 1.0f, 0, 0);
    menuGroup->fn_8008771C("Fog End", &mScene->mFog.mEnd, 0.0f, 10000.0f, 1.0f, 0, 0);
    menuGroup->fn_8008771C("Fog R", &mScene->mFog.mColor.r, 0.0f, 1.0f, 0.01f, 0, 0);
    menuGroup->fn_8008771C("Fog G", &mScene->mFog.mColor.g, 0.0f, 1.0f, 0.01f, 0, 0);
    menuGroup->fn_8008771C("Fog B", &mScene->mFog.mColor.b, 0.0f, 1.0f, 0.01f, 0, 0);

    menuGroup = lbl_8087EFA8->m04C->fn_8008937C("KeyLight");
    mScene->GetLight(0)->fn_80079BC8(menuGroup);
    menuGroup = lbl_8087EFA8->m04C->fn_8008937C("Ambient");
    menuGroup->fn_8008771C("Ambient R", &mScene->mAmbient.r, 0.0f, 1.0f, 0.01f, 0, 0);
    menuGroup->fn_8008771C("Ambient G", &mScene->mAmbient.g, 0.0f, 1.0f, 0.01f, 0, 0);
    menuGroup->fn_8008771C("Ambient B", &mScene->mAmbient.b, 0.0f, 1.0f, 0.01f, 0, 0);
    menuGroup->fn_8008771C("LS R", &mScene->mLS.r, 0.0f, 1.0f, 0.01f, 0, 0);
    menuGroup->fn_8008771C("LS G", &mScene->mLS.g, 0.0f, 1.0f, 0.01f, 0, 0);
    menuGroup->fn_8008771C("LS B", &mScene->mLS.b, 0.0f, 1.0f, 0.01f, 0, 0);

    mLayers[2] = new ((MemoryTag)6, "", "", 0) atn::LayerPrerender();
    mLayers[3] = new ((MemoryTag)6, "", "", 0) atn::LayerShadow();
    mLayers[0] = new ((MemoryTag)6, "", "", 0) atn::LayerOcclusionCPU();
    mLayers[4] = new ((MemoryTag)6, "", "", 0) atn::LayerReflect();
    mLayers[5] = 0;
    mLayers[1] = new ((MemoryTag)6, "", "", 0) atn::Layer2D("Composite");
    // inferred: m14 is 0 in the original for five of the layers (fourth argument of the constructor)
    mLayers[10] = new ((MemoryTag)6, "", "", 0) atn::Layer3D("3D Outline", -1, 1, 0);
    mLayers[6] = new ((MemoryTag)6, "", "", 0) atn::Layer3D("3D Object", 9, -1);
    mLayers[7] = new ((MemoryTag)6, "", "", 0) atn::LayerZPrePass();
    mLayers[8] = new ((MemoryTag)6, "", "", 0) atn::Layer3D("3D Alpha", 10, -1, 0);
    mLayers[9] = new ((MemoryTag)6, "", "", 0) atn::LayerPost3D();
    mLayers[11] = new ((MemoryTag)6, "", "", 0) atn::Layer3D("Effect", -1, -1, 0);
    mLayers[12] = new ((MemoryTag)6, "", "", 0) atn::Layer2D("2D Effect");
    mLayers[13] = new ((MemoryTag)6, "", "", 0) atn::Layer3D("3D Debug", -1, -1, 0);
    mLayers[14] = new ((MemoryTag)6, "", "", 0) atn::LayerPostFx();
    mLayers[15] = new ((MemoryTag)6, "", "", 0) atn::Layer2DBlur();
    mLayers[18] = new ((MemoryTag)6, "", "", 0) atn::Layer2D("2D Object");
    // inferred: Layer2D3D passes the 0 in its constructor in the original (over the inlining budget here)
    mLayers[16] = new ((MemoryTag)6, "", "", 0) atn::Layer2D3D();
    mLayers[17] = new ((MemoryTag)6, "", "", 0) atn::LayerPostFx();
    mLayers[19] = new ((MemoryTag)6, "", "", 0) atn::Layer2D("Debug");

    atn::MindowsFolder* layerMenu = lbl_8087EFA8->m04C->fn_8008937C("Layers");
    for (int i = 0; i < 20; ++i) {
        if (mLayers[i] != 0) {
            mLayers[i]->vf0C(layerMenu);
        }
    }
}

atn::RenderManager::FrameCallbackEntry::FrameCallbackEntry(boost::function<void(void*)> func, int arg)
    : mFunc(func), mArg(arg) {}

void atn::RenderManager::fn_800BD9C0(int queueCapacity, const std::string& name) {
    // inferred: allocates the draw queue buffer and the frame buffer, depth and light textures
    {
        MemoryMode_unk mode(0, 0x20);
        mQueueCapacity = queueCapacity;
        mQueueBuffer = (unsigned char*)::operator new[](queueCapacity, (MemoryTag)6,
                                                         (const char*)&lbl_8087D72C,
                                                         (const char*)&lbl_8087D728, 0);
    }
    fn_800C5644();
    fn_8007A100();

    unsigned int width = lbl_8087EEE0->mWidth;
    unsigned int height = lbl_8087EEE0->mHeight;
    unsigned int size = GXGetTexBufferSize((unsigned short)width, (unsigned short)height, 0x13, 0, 0);
    m79C = atn::MemoryManager::Instance()->AllocFromMem2(size, 0x20, (MemoryTag)6, "", "", 0, 0);
    m74C.fn_800D5B58(width, height, 6, 1, "FrameBuffer");
    GXInitTexObjLOD(&m74C.mObj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    fn_800BC468(&m530);
    fn_800BC618(&m50C, lbl_8087EFA8->m154);
    GXInitTexObj(&m77C, m79C, (unsigned short)width, (unsigned short)height, 3, 0, 0, 0);
    GXInitTexObjLOD(&m77C, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
}

void atn::RenderManager::fn_800BDB40(atn::Scene* scene) {
    mScene = scene;
    if (scene != 0) {
        return;
    }
    mScene = lbl_8087EFB8;
}


// inferred: bump allocation from the queue buffer (null when full); name invented
inline void* atn::RenderManager::AllocQueue_unk(int size) {
    int used = mQueueUsed;
    int next = used + size;
    if (next > mQueueCapacity) {
        return 0;
    }
    mQueueUsed = next;
    return mQueueBuffer + used;
}

void atn::RenderManager::AddRender(atn::IRender* render, int pass, float order) {
    if (mLayers[pass] == 0) {
        return;
    }
    atn::RenderEntry_unk* entry = (atn::RenderEntry_unk*)AllocQueue_unk(sizeof(atn::RenderEntry_unk));
    if (entry == 0) {
        return;
    }
    entry->mRender = render;
    entry->mOrder = order;
    entry->mNext = 0;
    entry->mNext = mPassHeads[pass];
    mPassHeads[pass] = entry;
    mPassCounts[pass]++;
}

// inferred: converts a color channel to a byte (inlined four times by fn_800BDBC8)
static inline unsigned int ColorChannel_unk(float value) {
    return value >= 1.0f ? 0xFF : (value <= 0.0f ? 0 : (unsigned int)(255.0f * value + 0.5f));
}

// inferred: graphics device (name invented)
static inline atn::GraphicsDevice_unk* Device_unk() {
    return lbl_8087EEE0;
}

// inferred: same as fn_800BDB40 but testing the stored scene (inlined in fn_800BDBC8; name invented)
static inline void ResetScene_unk(atn::RenderManager* manager, atn::Scene* scene) {
    manager->mScene = scene;
    if (manager->mScene == 0) {
        manager->mScene = lbl_8087EFB8;
    }
}

static inline void SetProjection3_unk(atn::RenderManager* manager, const atn::Matrix3x4& mtx) {
    manager->m7A0[3] = mtx;
}

// inferred: texture projections of the frame (an inline: its matrices are laid out in declaration order in
// the stack of fn_800BDBC8); name invented
static inline void SetTexProjections_unk(atn::RenderManager* manager) {
    using namespace atn;
    Matrix3x4 view;
    Matrix3x4 view2;
    Matrix3x4 work;
    Matrix3x4 result;
    Matrix3x4 inv;
    fn_800D5F68(work.m, 1, -1, -1, 0);
    manager->m7A0[2] = work;
    if (manager->m554 != 0) {
        view = manager->mCamera.mInvView;
        view.m[0][3] = 0.0f;
        view.m[1][3] = 0.0f;
        view.m[2][3] = 0.0f;
        view2 = manager->m558.mView;
        view2.m[0][3] = 0.0f;
        view2.m[1][3] = 0.0f;
        view2.m[2][3] = 0.0f;
        PSMTXConcat(view2.m, view.m, inv.m);
        PSMTXConcat(manager->m7A0[2].m, inv.m, result.m);
        manager->m7A0[2] = result;
    }
    Matrix3x4 work2;
    fn_800D5F68(work2.m, 2, -1, -1, 0);
    manager->m7A0[0] = work2;
    Matrix3x4 work3;
    fn_800D5F68(work3.m, 3, -1, -1, 0);
    manager->m7A0[1] = work3;
    Matrix3x4 work4;
    fn_800D5F68(work4.m, 4, -1, -1, 0);
    SetProjection3_unk(manager, work4);
}

// inferred: size of the virtual screen (normal functions, inlined here and dropped by the linker: their constants go in
// front of the ones of fn_800BDBC8 in the pool, 0x808810B0); names invented
float ScreenWidth_unk() { return 640.0f; }
float ScreenHeight_unk() { return 448.0f; }

// inferred: draws the frame: sorts the draw lists of the passes, then lets each layer queue and draw them.
void atn::RenderManager::fn_800BDBC8() {
    atn::GraphicsDevice_unk* device = Device_unk();

    {
        atn::SimpleVector<atn::RenderEntry_unk*> entries;
        for (int pass = 0; pass < 20; ++pass) {
            entries.reserve(mPassCounts[pass]);
            atn::RenderEntry_unk* entry = mPassHeads[pass];
            if (entry != 0) {
                entries.mSize = 0;
                while (entry != 0) {
                    entries.push_back(entry);
                    entry = entry->mNext;
                }
                Sort_unk(&entries[0], &entries[0] + entries.size(), RenderEntryLess_unk());
                for (unsigned int i = 0; i < entries.size(); ++i) {
                    if (i == entries.size() - 1) {
                        entries[i]->mNext = 0;
                    } else {
                        entries[i]->mNext = entries[i + 1];
                    }
                }
                mPassHeads[pass] = entries[0];
            }
        }
    }

    if (lbl_8087EFA8->m01C != 0 && device->mWide != 0) {
        float extent;
        float safe = 514.2857f;
        float w = ScreenWidth_unk();
        extent = w - safe;
        float left = w - 0.5f * extent;
        float right = 0.5f * extent;
        float top = 0.0f;
        float bottom = ScreenHeight_unk();
        lbl_8087EEB0->mA0 = 0x13;
        lbl_8087EEB0->fn_8006144C(left, top, left, bottom, 0xFFFF0000, 0.0f);
        lbl_8087EEB0->fn_8006144C(right, bottom, right, top, 0xFFFF0000, 0.0f);
        lbl_8087EEB0->mA0 = 0x12;
    }

    if (lbl_8087EFA8->m018 != 0) {
        float my, mx;
        mx = 0.07800001f;
        my = 0.095999986f;
        float left = 640.0f * mx;
        float top = 448.0f * my;
        float right = 640.0f * (1.0f - mx);
        float bottom = 448.0f * (1.0f - my);
        lbl_8087EEB0->mA0 = 0x13;
        lbl_8087EEB0->fn_8006144C(left, top, right, top, 0xFFFFFF00, 0.0f);
        lbl_8087EEB0->fn_8006144C(right, top, right, bottom, 0xFFFFFF00, 0.0f);
        lbl_8087EEB0->fn_8006144C(right, bottom, left, bottom, 0xFFFFFF00, 0.0f);
        lbl_8087EEB0->fn_8006144C(left, bottom, left, top, 0xFFFFFF00, 0.0f);
        lbl_8087EEB0->mA0 = 0x12;

        float m = 0.065f;
        left = 640.0f * m;
        top = 448.0f * m;
        right = 640.0f * (1.0f - m);
        bottom = 448.0f * (1.0f - m);
        lbl_8087EEB0->mA0 = 0x13;
        lbl_8087EEB0->fn_8006144C(left, top, right, top, 0xFFFFFFFF, 0.0f);
        lbl_8087EEB0->fn_8006144C(right, top, right, bottom, 0xFFFFFFFF, 0.0f);
        lbl_8087EEB0->fn_8006144C(right, bottom, left, bottom, 0xFFFFFFFF, 0.0f);
        lbl_8087EEB0->fn_8006144C(left, bottom, left, top, 0xFFFFFFFF, 0.0f);
        lbl_8087EEB0->mA0 = 0x12;
    }

    lbl_8087EF8C->mAlloc.mUsed = 0;
    unsigned int red = ColorChannel_unk(lbl_8087EFA8->m03C.r);
    unsigned int green = ColorChannel_unk(lbl_8087EFA8->m03C.g);
    unsigned int blue = ColorChannel_unk(lbl_8087EFA8->m03C.b);
    unsigned int alpha = ColorChannel_unk(lbl_8087EFA8->m03C.a);
    device->mClearColor = (alpha << 24) | (red << 16) | (green << 8) | blue;
    device->fn_8007192C();

    ResetScene_unk(this, 0);
    if (m8B0.mFunc != 0) {
        m8B0.mFunc((void*)m8B0.mArg);
    }
    m0FC = Vector2_unk(0.0f, 0.0f);
    lbl_8087EEE0->fn_80075DEC();
    if (lbl_8087EFA8->m004 != 0) {
        fn_8007A4CC__13LightList_unkFv(lbl_8087EEF8);
    }

    for (int pass = 0; pass < 20; ++pass) {
        if (pass == 3 && lbl_8087EFA8->m104.mEnabled == 0) {
            continue;
        }
        if (pass == 4 && m54960 == 0) {
            continue;
        }
        m2F8 = pass;
        IRenderLayer* layer = mLayers[pass];
        if (layer != 0 && layer->m04 != 0) {
            layer->vf10(mPassHeads[pass]);
        }
    }

    SetTexProjections_unk(this);
    m7A0[4].SetIdentity();

    LCEnable();
    for (int pass = 0; pass < 20; ++pass) {
        m890 = 0;
        if (pass == 3 && lbl_8087EFA8->m104.mEnabled == 0) {
            continue;
        }
        if (pass == 4 && m54960 == 0) {
            continue;
        }
        m2F8 = pass;
        if (mLayers[pass] != 0 && mLayers[pass]->m04 != 0 && mPassHeads[pass] != 0) {
            mKeys.mSize = 0;
            mCmds.mSize = 0;
            mLayers[pass]->vf1C();
            mLayers[pass]->vf14(mPassHeads[pass]);
            if (lbl_8087EFA8->m39C != 0 && mCmds.mSize != 0) {
                mKeys.mData->fn_800BECF0(mKeys.mSize);
            }
            for (unsigned int i = 0; i < mCmds.mSize; ++i) {
                fn_8009DE60(&mCmds.mData[mKeys.mData[i].mIndex], 0.0f);
            }
            mLayers[pass]->vf18(mPassHeads[pass]);
            mLayers[pass]->vf20();
        }
        for (unsigned int i = 0; i < mResolveCount; ++i) {
            if (pass == mResolve[i].mFormat) {
                device->fn_80071D80(mResolve[i].mTex);
            }
        }
    }
    LCDisable();

    if (m8C8.mFunc != 0) {
        m8C8.mFunc((void*)m8C8.mArg);
    }
    memset(mPassHeads, 0, sizeof(mPassHeads));
    memset(mPassCounts, 0, sizeof(mPassCounts));
    mQueueUsed = 0;
    lbl_8087EEB0->m04.m08 = 0; // inferred: used bytes of the 2D command buffer (0xC on the Wii)
    mResolveCount = 0;
    m54960 = 0;
    if (m8E0.mFunc != 0) {
        m8E0.mFunc((void*)m8E0.mArg);
    }
    device->fn_80071AFC();
    if (m8F8.mFunc != 0) {
        m8F8.mFunc((void*)m8F8.mArg);
    }
}

// inferred: radix sort of the draw keys, one byte per pass, through a buffer on the stack
void DrawSortKey_unk::fn_800BECF0(unsigned int count) {
    unsigned char buffer[0x8000];
    DrawSortKey_unk* tmp = (DrawSortKey_unk*)buffer;
    fn_800BEDA8(0, this, tmp, count);
    fn_800BEDA8(8, tmp, this, count);
    fn_800BEDA8(16, this, tmp, count);
    fn_800BEDA8(24, tmp, this, count);
}


// inferred: one pass of the radix sort of the draw keys (stable counting sort on the byte at `shift`)
extern "C" void fn_800BEDA8(int shift, const DrawSortKey_unk* in, DrawSortKey_unk* out, unsigned int count) {
    unsigned int histogram[256];
    memset(histogram, 0, sizeof(histogram));
    const DrawSortKey_unk* p = in;
    for (unsigned int n = count; n != 0; n--) {
        histogram[((unsigned int)p->mKey >> shift) & 0xFF]++;
        p++;
    }
    unsigned int offset = 0;
    unsigned int* h = histogram;
    for (int i = 0; i < 256; i++) {
        unsigned int c = *h;
        *h = offset;
        offset += c;
        h++;
    }
    p = in;
    for (unsigned int n = count; n != 0; n--) {
        out[histogram[((unsigned int)p->mKey >> shift) & 0xFF]++] = *p;
        p++;
    }
}

#include "std/SortUtil_unk.h"

template <class T, class Compare>
static inline T* MinElement_unk(T* first, T* last, Compare& comp) {
    T* result = first;
    if (first != last) {
        for (++first; first != last; ++first) {
            if (comp(*first, *result)) {
                result = first;
            }
        }
    }
    return result;
}

// inferred: selection sort of the short ranges (MSL __selection_sort)
template <class T, class Compare>
static inline void SelectionSort_unk(T* first, T* last, Compare& comp) {
    if (first != last) {
        for (; first != last - 1; first++) {
            T* min = MinElement_unk(first, last, comp);
            if (min != first) {
                Swap_unk(*min, *first);
            }
        }
    }
}

template <class T, class Compare>
void Median3_unk(T* a, T* b, T* c, Compare& comp);

// inferred: MSL __sort (std::sort) of the pass lists, as atn/Loader.cpp Sort_unk: 0x800BF0EC (comparison by
// value) and 0x800BF558 (by reference, recursive part)
template <class T, class Compare>
static void Sort_unk(T* first, T* last, Compare comp) {
    typedef typename Ref_unk<Compare>::type CompareRef;
    static int sOffset = -4; // inferred: lbl_8087D900 and lbl_8087D904 (one per instantiation)
    while (true) {
        int n = last - first;
        if (n <= 1) {
            return;
        }
        if (n <= 20) {
            SelectionSort_unk(first, last, comp);
            return;
        }
        T* a = first + (n / 4 + sOffset % 5);
        if (++sOffset >= 5) {
            sOffset = -4;
        }
        int n3 = n * 3 / 4;
        T* b = first + (n3 + sOffset % 5);
        if (++sOffset >= 5) {
            sOffset = -4;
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
            Sort_unk<T, CompareRef>(first, i, comp);
            first = i;
        } else {
            Sort_unk<T, CompareRef>(i, last, comp);
            last = i;
        }
    }
}


// inferred: MSL __sort3 (median of three of std::sort)
template <class T, class Compare>
static void Median3_unk(T* a, T* b, T* c, Compare& comp) {
    bool ac = !comp(*c, *a);
    bool bc = !comp(*b, *c);
    if (ac && bc) {
        return;
    }
    if (!ac && !bc) {
        Swap_unk(*a, *b);
        return;
    }
    if (comp(*b, *a)) {
        Swap_unk(*a, *b);
    }
    if (ac) {
        Swap_unk(*b, *c);
    } else {
        Swap_unk(*a, *c);
    }
}
// emitted here in the original (after fn_800BEDA8)
template void Sort_unk<atn::RenderEntry_unk*, RenderEntryLess_unk>(atn::RenderEntry_unk**, atn::RenderEntry_unk**,
                                                                  RenderEntryLess_unk);

void atn::RenderManager::fn_800BFAC4() {}

atn::Vector3 atn::RenderManager::GetScreenPosition(const atn::Vector3& pos) const {
    float projection[7];
    projection[0] = 0.0f; // inferred: GX_PERSPECTIVE
    projection[1] = mCamera.mProj.m[0][0];
    projection[2] = mCamera.mProj.m[0][2];
    projection[3] = mCamera.mProj.m[1][1];
    projection[4] = mCamera.mProj.m[1][2];
    projection[5] = mCamera.mProj.m[2][2];
    projection[6] = mCamera.mProj.m[2][3];
    float viewport[6];
    GXGetViewportv(viewport);
    atn::Vector3 out;
    GXProject(pos.x, pos.y, pos.z, mCamera.mView.m, projection, viewport, &out.x, &out.y, &out.z);
    return out;
}

void atn::RenderManager::fn_800BFB70() {
    // inferred: full screen quad in white
    fn_800BFC18(atn::Color(1.0f, 1.0f, 1.0f, 1.0f), 0.0f, 0.0f);
}

static inline void DrawQuad_unk(atn::RenderManager* self, const atn::Color& c, unsigned int width, unsigned int height, float a, float b) {
    self->fn_800BFCB4(c, c, c, c, width, height, a, b);
}

void atn::RenderManager::fn_800BFC18(atn::Color color, float a, float b) {
    // inferred: full screen quad of one color
    atn::Color c(color);
    unsigned int width = lbl_8087EEE0->mWidth;
    unsigned int height = lbl_8087EEE0->mHeight;
    DrawQuad_unk(this, c, width, height, a, b);
}

// inferred: ARGB word to GXColor (as in atn/GraphicsDevice.cpp)
static inline GXColor ToGXColor_unk(unsigned int argb) {
    GXColor color;
    color.r = argb >> 16;
    color.g = argb >> 8;
    color.b = argb;
    color.a = argb >> 24;
    return color;
}

// inferred: color as an ARGB word (as fn_800BDBC8 builds the clear color)
inline unsigned int ColorToARGB_unk(const atn::Color& c) {
    unsigned int r = ColorChannel_unk(c.r);
    unsigned int g = ColorChannel_unk(c.g);
    unsigned int b = ColorChannel_unk(c.b);
    unsigned int a = ColorChannel_unk(c.a);
    return b | ((g << 8) | ((a << 24) | (r << 16)));
}

// inferred: write gather pipe of the GX FIFO (as in atn/DrawHelper.cpp)
union RenderWGPipe_unk {
    float f;
    unsigned char u8;
};
#define GXWGFifo (*(volatile RenderWGPipe_unk*)0xCC008000)

static inline void GXPosition3f32(float x, float y, float z) {
    GXWGFifo.f = x;
    GXWGFifo.f = y;
    GXWGFifo.f = z;
}
static inline void GXColor4u8(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
    GXWGFifo.u8 = r;
    GXWGFifo.u8 = g;
    GXWGFifo.u8 = b;
    GXWGFifo.u8 = a;
}
static inline void GXTexCoord2f32(float s, float t) {
    GXWGFifo.f = s;
    GXWGFifo.f = t;
}

// inferred: screen quad of width x height at (x, y) with a color in each corner (top left, top right,
// bottom left, bottom right)
// NONMATCHING: 93.6% (logica comparada con audit/emu.py 2026-12-23) - order of the byte stores of the GXColor and scheduling of the vertex writes
void atn::RenderManager::fn_800BFCB4(atn::Color color0, atn::Color color1, atn::Color color2,
                                      atn::Color color3, unsigned int width, unsigned int height, float x,
                                      float y) {
    static float sFar = -16777215.0f; // inferred: statics of the function (their loads are not ordered with the stores)
    static float sDepth = 1.0f;
    atn::GraphicsDevice_unk* device = lbl_8087EEE0;
    atn::GXStateBits_unk state = device->mState;
    device->fn_80076760(8, 1);
    device->fn_80076760(9, 7);
    device->fn_80076760(10, 0);
    lbl_8087EEE0->fn_800761A8();
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(11, 1);
    GXSetVtxDesc(13, 1);
    GXColor c0 = ToGXColor_unk(ColorToARGB_unk(color0));
    GXColor c1 = ToGXColor_unk(ColorToARGB_unk(color1));
    GXColor c2 = ToGXColor_unk(ColorToARGB_unk(color2));
    GXColor c3 = ToGXColor_unk(ColorToARGB_unk(color3));
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 11, 1, 5, 0);
    GXSetVtxAttrFmt(0, 13, 1, 4, 0);
    float projection[4][4];
    C_MTXOrtho(projection, 0.0f, (int)height, 0.0f, (int)width, 0.0f, sFar);
    GXSetProjection(projection, 1);
    float position[3][4];
    PSMTXIdentity(position);
    GXLoadPosMtxImm(position, 0);
    GXSetCurrentMtx(0);
    GXBegin(0x80, 0, 4);
    int w = width;
    int h = height;
    GXPosition3f32(x, y, sDepth);
    GXColor4u8(c0.r, c0.g, c0.b, c0.a);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(w + x, y, sDepth);
    GXColor4u8(c1.r, c1.g, c1.b, c1.a);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(w + x, h + y, sDepth);
    GXColor4u8(c3.r, c3.g, c3.b, c3.a);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(x, h + y, sDepth);
    GXColor4u8(c2.r, c2.g, c2.b, c2.a);
    GXTexCoord2f32(0.0f, 1.0f);
    lbl_8087EEE0->fn_80076A28(&state);
}

void atn::RenderManager::fn_800C0508(int clear) {
    unsigned int width = lbl_8087EEE0->mWidth;
    unsigned int height = lbl_8087EEE0->mHeight;
    GXSetTexCopySrc(0, 0, (unsigned short)width, (unsigned short)height);
    GXSetTexCopyDst((unsigned short)width, (unsigned short)height, 6, 0);
    GXCopyTex(m74C.mImage, (unsigned char)clear);
    GXPixModeSync();
}

void atn::RenderManager::fn_800C0590(int clear, int format) {
    // inferred: copies the frame buffer into m79C and rebuilds its texture object m77C
    unsigned int width = lbl_8087EEE0->mWidth;
    unsigned int height = lbl_8087EEE0->mHeight;
    GXSetTexCopySrc(0, 0, (unsigned short)width, (unsigned short)height);
    GXSetTexCopyDst((unsigned short)width, (unsigned short)height, format, 0);
    GXCopyTex(m79C, (unsigned char)clear);
    GXPixModeSync();
    if (format != 0x16) {
        GXInitTexObj(&m77C, m79C, (unsigned short)width, (unsigned short)height, 3, 0, 0, 0);
        GXInitTexObjLOD(&m77C, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    } else {
        GXInitTexObj(&m77C, m79C, (unsigned short)width, (unsigned short)height, 0x16, 0, 0, 0);
        GXInitTexObjLOD(&m77C, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    }
}

// inferred: near and far planes of a camera (names invented)
static inline float NearOf_unk(const atn::Camera& camera) {
    return camera.mNear;
}

static inline float FarOf_unk(const atn::Camera& camera) {
    return camera.mFar;
}

// inferred: fog colour (m8A0-m8AC: r, g, b, a) as GXColor (name invented); the original builds it in an inline
static inline GXColor FogColorOf_unk(const float* rgba) {
    GXColor c;
    c.r = (unsigned char)(255.0f * rgba[0]);
    c.g = (unsigned char)(255.0f * rgba[1]);
    c.b = (unsigned char)(255.0f * rgba[2]);
    c.a = (unsigned char)(255.0f * rgba[3]);
    return c;
}


void atn::RenderManager::fn_800C06B0(const atn::FogSettings* fog) {
    if (lbl_8087EFA8->m02C != 0) {
        fn_800C08B0();
        return;
    }

    if (m890 != 0 && fog->mMode == m894 &&
        fog->mStart == m898 &&
        fog->mEnd == m89C &&
        fog->mColor.r == m8A0 &&
        fog->mColor.g == m8A4 &&
        fog->mColor.b == m8A8) {
        return;
    }
    int fogType = fog->mMode;
    m894 = fogType;
    m898 = fog->mStart;
    m89C = fog->mEnd;
    *(int*)&m8A0 = *(const int*)&fog->mColor.r;
    *(int*)&m8A4 = *(const int*)&fog->mColor.g;
    *(int*)&m8A8 = *(const int*)&fog->mColor.b;
    *(int*)&m8AC = *(const int*)&fog->mColor.a;
    m890 = 1;

    int type = 0;
    switch (fogType) {
    case 0: type = 0; break;
    case 1: type = 2; break;
    case 2: type = 4; break;
    case 3: type = 5; break;
    case 4: type = 6; break;
    case 5: type = 7; break;
    }
    GXColor arg = FogColorOf_unk(&m8A0);
    GXSetFog(type, m898, m89C, NearOf_unk(mCamera), FarOf_unk(mCamera), &arg);
}

void atn::RenderManager::fn_800C08B0() {
    if (m890 != 0) {
        m890 = 0;
        unsigned int color = 0;
        float farZ = mCamera.mFar;
        float nearZ = mCamera.mNear;
        GXSetFog(0, 0.0f, 0.0f, nearZ, farZ, &color);
    }
}

atn::Matrix3x4 atn::RenderManager::fn_800C0900(int mode, int a, int b, const atn::Sphere* bounds) {
    atn::Matrix3x4 out;
    switch (mode) {
    case 1:
        out = m7A0[2];
        break;
    case 2:
        out = m7A0[0];
        break;
    case 3:
        out = m7A0[1];
        break;
    case 4:
        if (a <= 0) {
            out = m7A0[3];
        } else {
            fn_800D5F68(out.m, 4, a, b, bounds);
        }
        break;
    default:
        out = m7A0[4];
        break;
    }
    return out;
}

int atn::RenderManager::fn_800C0A50(const atn::AABB_unk* bounds) {
    atn::LayerOcclusionCPU* pass = static_cast<atn::LayerOcclusionCPU*>(mLayers[0]);
    if (pass != 0) {
        return !pass->fn_800B5994(bounds);
    }
    return 1;
}

atn::Texture_unk* atn::RenderManager::fn_800C0A8C() {
    return &static_cast<atn::LayerReflect*>(mLayers[4])->mTexture;
}

atn::Texture_unk* atn::RenderManager::fn_800C0A98() {
    return &static_cast<atn::LayerReflect*>(mLayers[5])->mTexture;
}

extern "C" void fn_800C0AA4(unsigned char* data, unsigned int width, unsigned int height,
                               unsigned int xShift, unsigned int yShift, unsigned int elementSize,
                               unsigned int rowStride, unsigned char* scratch) {
    // inferred: rearranges the blocks of each band through the scratch rows
    unsigned int blocksX = width >> xShift;
    unsigned int blocksY = height >> yShift;
    unsigned int bandSize = rowStride << yShift;
    unsigned int blockY = 0;
    unsigned char* p = data;
    unsigned char* tmp = scratch;
    unsigned int stride = rowStride;
    unsigned int size = elementSize;
    for (; blockY < blocksY; ++blockY) {
        memcpy(tmp, p, bandSize);
        unsigned int blockX;
        unsigned char* src;
        unsigned int row;
        unsigned int i;
        for (blockX = 0; blockX < blocksX; ++blockX) {
            src = tmp + blockX * size;
            for (row = 0; row < (1u << yShift); ++row) {
                for (i = 0; i < size; ++i) {
                    p[i] = src[i];
                }
                p += size;
                src += stride;
            }
        }
    }
}

extern "C" void fn_800C0BF8(unsigned char* data, unsigned int width, unsigned int height,
                               unsigned int xShift, unsigned int yShift, unsigned int elementSize,
                               unsigned int rowStride, unsigned char* scratch) {
    // inferred: inverse of fn_800C0AA4
    unsigned int blocksX = width >> xShift;
    unsigned int blocksY = height >> yShift;
    unsigned int bandSize = rowStride << yShift;
    unsigned int blockY = 0;
    unsigned char* p = data;
    unsigned char* tmp = scratch;
    unsigned int stride = rowStride;
    unsigned int size = elementSize;
    for (; blockY < blocksY; ++blockY) {
        unsigned char* band = p;
        unsigned int blockX = 0;
        unsigned int offset = 0;
        for (; blockX < blocksX; ++blockX) {
            unsigned int row = 0;
            unsigned int i;
            unsigned char* dst = tmp + offset;
            for (; row < (1u << yShift); ++row) {
                for (i = 0; i < size; ++i) {
                    dst[i] = p[i];
                }
                dst += stride;
                p += size;
            }
            offset += size;
        }
        memcpy(band, tmp, bandSize);
    }
}

extern "C" int fn_800C0D4C(unsigned char* image, unsigned int format, unsigned int width,
                             unsigned int height) {
    // inferred: converts supported GX texture layouts to tiled storage and flushes the image.
    unsigned char scratch[0x2000];
    switch (format) {
    case 0:
    case 8:
        fn_800C0AA4(image, width, height, 3, 3, 4, width >> 1, scratch);
        DCFlushRange(image, (width * height) >> 1);
        break;
    case 1:
    case 2:
    case 9:
        fn_800C0AA4(image, width, height, 3, 2, 8, width, scratch);
        DCFlushRange(image, width * height);
        break;
    case 3:
    case 4:
    case 5:
        fn_800C0AA4(image, width, height, 2, 2, 8, width << 1, scratch);
        DCFlushRange(image, (width * height) << 1);
        break;
    case 6: {
        unsigned int blocksWide;
        unsigned int blocksHigh;
        unsigned int y;
        unsigned int rowBytes;
        unsigned int stride;
        unsigned char* tile;
        tile = image;
        stride = width << 2;
        blocksWide = width >> 2;
        blocksHigh = height >> 2;
        rowBytes = width << 4;
        y = 0;
        unsigned int pairs = 2;
        for (; y < blocksHigh; y++) {
            memcpy(scratch, tile, rowBytes);
            unsigned int x;
            x = 0;
            for (; x < blocksWide; x++) {
                const unsigned char* src = scratch + x * 16;
                for (unsigned int k = 0; k < pairs; k++) {
                    tile[0] = src[0];
                    tile[1] = src[1];
                    tile[32] = src[2];
                    tile[33] = src[3];
                    tile[2] = src[4];
                    tile[3] = src[5];
                    tile[34] = src[6];
                    tile[35] = src[7];
                    tile[4] = src[8];
                    tile[5] = src[9];
                    tile[36] = src[10];
                    tile[37] = src[11];
                    tile[6] = src[12];
                    tile[7] = src[13];
                    tile[38] = src[14];
                    tile[39] = src[15];
                    src += stride;
                    tile[8] = src[0];
                    tile[9] = src[1];
                    tile[40] = src[2];
                    tile[41] = src[3];
                    tile[10] = src[4];
                    tile[11] = src[5];
                    tile[42] = src[6];
                    tile[43] = src[7];
                    tile[12] = src[8];
                    tile[13] = src[9];
                    tile[44] = src[10];
                    tile[45] = src[11];
                    tile[14] = src[12];
                    tile[15] = src[13];
                    tile[46] = src[14];
                    tile[47] = src[15];
                    src += stride;
                    tile += 16;
                }
                tile += 32;
            }
        }
        DCFlushRange(image, (width * height) << 2);
        break;
    }
    }
    return 1;
}

extern "C" int fn_800C0FBC(unsigned char* image, unsigned int format, unsigned int width,
                             unsigned int height) {
    // inferred: converts supported GX texture layouts back to linear storage and flushes the image.
    unsigned char scratch[0x2000];
    switch (format) {
    case 0:
    case 8:
        fn_800C0BF8(image, width, height, 3, 3, 4, width >> 1, scratch);
        DCFlushRange(image, (width * height) >> 1);
        break;
    case 1:
    case 2:
    case 9:
        fn_800C0BF8(image, width, height, 3, 2, 8, width, scratch);
        DCFlushRange(image, width * height);
        break;
    case 3:
    case 4:
    case 5:
        fn_800C0BF8(image, width, height, 2, 2, 8, width << 1, scratch);
        DCFlushRange(image, (width * height) << 1);
        break;
    case 6:
    case 22: {
        unsigned int blocksWide;
        unsigned int blocksHigh;
        unsigned int y;
        unsigned int rowBytes;
        unsigned int stride;
        unsigned char* tile;
        tile = image;
        stride = width << 2;
        blocksWide = width >> 2;
        blocksHigh = height >> 2;
        rowBytes = width << 4;
        y = 0;
        unsigned int pairs = 2;
        for (; y < blocksHigh; y++) {
            unsigned char* row = tile;
            for (unsigned int x = 0; x < blocksWide; x++) {
                unsigned char* dst = scratch + x * 16;
                for (unsigned int k = 0; k < pairs; k++) {
                    dst[0] = tile[0];
                    dst[1] = tile[1];
                    dst[2] = tile[32];
                    dst[3] = tile[33];
                    dst[4] = tile[2];
                    dst[5] = tile[3];
                    dst[6] = tile[34];
                    dst[7] = tile[35];
                    dst[8] = tile[4];
                    dst[9] = tile[5];
                    dst[10] = tile[36];
                    dst[11] = tile[37];
                    dst[12] = tile[6];
                    dst[13] = tile[7];
                    dst[14] = tile[38];
                    dst[15] = tile[39];
                    dst += stride;
                    dst[0] = tile[8];
                    dst[1] = tile[9];
                    dst[2] = tile[40];
                    dst[3] = tile[41];
                    dst[4] = tile[10];
                    dst[5] = tile[11];
                    dst[6] = tile[42];
                    dst[7] = tile[43];
                    dst[8] = tile[12];
                    dst[9] = tile[13];
                    dst[10] = tile[44];
                    dst[11] = tile[45];
                    dst[12] = tile[14];
                    dst[13] = tile[15];
                    dst[14] = tile[46];
                    dst[15] = tile[47];
                    tile += 16;
                    dst += stride;
                }
                tile += 32;
            }
            memcpy(row, scratch, rowBytes);
        }
        DCFlushRange(image, (width * height) << 2);
        break;
    }
    }
    return 1;
}

atn::Scene* atn::RenderManager::fn_800C122C(atn::Sphere sphere) {
    // inferred: run the configured sphere-to-scene callback and fall back to the stored scene.
    // NONMATCHING: 96.75% - callback invoker data label and aggregate load order differ.
    if (mMapHit) {
        atn::Scene* scene = mMapHit(sphere, mMapHitArg);
        if (scene != 0) {
            return scene;
        }
    }
    return mScene;
}

atn::Scene* atn::RenderManager::fn_800C1424() {
    // inferred: scene of a unit sphere at the camera position (m54964) or at its target
    atn::Sphere sphere;
    sphere.mCenter = m54964 != 0 ? mCamera.mPos : mCamera.mTarget;
    sphere.mRadius = 1.0f;
    return fn_800C122C(sphere);
}

void atn::RenderManager::AddResolveTexture(atn::Texture_unk* tex, int format) {
    // inferred: preserve the by-value texture/format temporary before enqueueing the pair.
    struct TextureFormatPair {
        void* texture;
        int format;
    };
    volatile TextureFormatPair pair;
    pair.texture = tex;
    pair.format = format;
    int* count = &mResolveCount;
    unsigned char* entry = (unsigned char*)&mResolve[*count];
    if (entry != 0) {
        *(void**)entry = tex;
        *(int*)(entry + sizeof(void*)) = format;
    }
    ++*count;
}

float atn::RenderManager::fn_800C169C(const atn::AABB_unk* bounds) {
    void* pass = *(void**)this;
    if (pass != 0) {
        return ((atn::LayerOcclusionCPU*)pass)->fn_800B6218(bounds);
    }
    return 0.0f;
}

atn::Scene* atn::RenderManager::fn_800C16B4() {
    return lbl_8087EFB8;
}

// inferred: near plane and z of the 2D projection (.sdata of this unit; defined last, after the two sOffset of
// the Sort_unk instances, which come first in the original)
