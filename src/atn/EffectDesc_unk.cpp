#include "atn/RenderSetting_unk.h"
#include "atn/Memory.h"
#include "atn/GXDecl.h"
#include "atn/Light_unk.h"
#include "atn/Model_unk.h"
#include "math/Vec.h"
#include "atn/EffectSystem_unk.h"
#include "atn/RenderManager.h"
#include "atn/Scene.h"
#include "atn/GraphicsDevice.h"

// Sorted drawing of the effect primitives: polygon strips (items A, 0x70 bytes) and models (items B,
// 0x5C bytes) are queued by the effect system while it updates, bucket-sorted by view depth and
// drawn afterwards, with a near fade ("Effect" debug menu: FadeNear, FadeNearWidth). Names invented.

extern "C" {
void GXBegin(int type, int fmt, unsigned short count);
void GXSetChanMatColor(int chan, GXColor color);
void GXSetChanAmbColor(int chan, GXColor color);
void GXClearVtxDesc();
void GXSetVtxDesc(int attr, int type);
void GXSetVtxAttrFmt(int fmt, int attr, int cnt, int type, unsigned char frac);
void GXLoadPosMtxImm(const float mtx[][4], unsigned int id);
void GXLoadNrmMtxImm(const float mtx[][4], unsigned int id);
void GXSetCurrentMtx(unsigned int id);
void GXSetTevAlphaIn(int stage, int a, int b, int c, int d);
void GXSetTevAlphaOp(int stage, int op, int bias, int scale, unsigned char clamp, int outReg);
void GXSetTevKAlphaSel(int stage, int sel);
void GXLoadLightObjImm(const GXLightObj* obj, int light);
void PSMTXInverse(const float src[][4], float inv[][4]);
void PSMTXTranspose(const float src[][4], float xpose[][4]);
}

extern "C" void* memset(void* dst, int c, unsigned long n);
extern "C" void PSVECNormalize(const atn::Vector3* src, atn::Vector3* dst);

// inferred: write gather pipe of the GX FIFO (as in atn/LensFlare.cpp)
union EffectWGPipe_unk {
    float f;
    unsigned int u;
};
#define GXWGFifo (*(volatile EffectWGPipe_unk*)0xCC008000)

// inferred: the GX vertex writers of the SDK (static inline there)
static inline void GXPosition3f32(float x, float y, float z) {
    GXWGFifo.f = x;
    GXWGFifo.f = y;
    GXWGFifo.f = z;
}
static inline void GXNormal3f32(float x, float y, float z) {
    GXWGFifo.f = x;
    GXWGFifo.f = y;
    GXWGFifo.f = z;
}
static inline void GXTexCoord2f32(float s, float t) {
    GXWGFifo.f = s;
    GXWGFifo.f = t;
}

// inferred: debug menu entries (see atn/LensFlare.cpp)
extern "C" atn::RenderConfig* lbl_8087EFA8;


// inferred: renderer (automatic names)
// inferred: the graphics device (atn/GraphicsDevice.h)
typedef atn::GraphicsDevice_unk EffectRender_unk;
extern "C" EffectRender_unk* lbl_8087EEE0;

// inferred: vertex of a strip (position and uv)
#include "atn/EffectVertex_unk.h"

// inferred: queued strip (0x70 bytes)
struct EffectStrip_unk {
    EffectStrip_unk();
    float mDepth;               // 0x00
    EffectStrip_unk* mNext;     // 0x04
    unsigned int mFlags;        // 0x08
    void* m0C;
    void* m10;
    EffectVertex_unk* mVerts;   // 0x14
    int mCount;                 // 0x18
    float mColor[4];            // 0x1C
    atn::Vector3 mCenter;       // 0x2C
    float m38;
    atn::Matrix3x4 mMtx;        // 0x3C
    atn::Scene* mScene;         // 0x6C: inferred: scene of the strip (its fog is set before drawing it)
};

// inferred: queued model (0x5C bytes)
// inferred: color of a queued model, cleared by its constructor
struct EffectItemColor_unk {
    EffectItemColor_unk() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}
    float r, g, b, a;
};

struct EffectModelItem_unk {
    EffectModelItem_unk();
    float mDepth;                 // 0x00
    EffectModelItem_unk* mNext;   // 0x04
    unsigned int mFlags;          // 0x08
    void* mModel;                 // 0x0C
    atn::Matrix3x4 mMtx;          // 0x10
    EffectItemColor_unk mColor;   // 0x40
    float m50;
    float m54;
    int m58;
};

static int sMaxStrips = 0x800;
static int sMaxModels = 0x400;
static int sMaxBuf = 0x100;
static float sFadeNear = -15.0f;
static float sFadeNearWidth = 30.0f;

static int sMaxVerts = sMaxStrips * 8;
static void** sBuckets;
static float sStripNear;
static float sStripFar;
static EffectStrip_unk* sStrips;
static int sStripCount;
static float sModelNear;
static float sModelFar;
static EffectModelItem_unk* sModels;
static int sModelCount;
static void** sBuf;
static int sBufCount;
static EffectVertex_unk* sVerts;
static int sVertPos;
static int sVertUsed;

// inferred: allocates the queues
extern "C" void fn_80234A8C(int strips, int models, int buf, int verts) {
    sMaxStrips = strips;
    sMaxModels = models;
    sMaxBuf = buf;
    if (verts < 0) {
        sMaxVerts = strips * 8;
    }
    sBuckets = new ((MemoryTag)7, "", "", 0) void*[0x400];
    sStrips = new ((MemoryTag)7, "", "", 0) EffectStrip_unk[sMaxStrips];
    sModels = new ((MemoryTag)7, "", "", 0) EffectModelItem_unk[sMaxModels];
    // inferred: raw storage (EffectVertex_unk has a Vector3, whose empty constructor is not called)
    sVerts = (EffectVertex_unk*)new ((MemoryTag)7, "", "", 0) unsigned char[sMaxVerts * sizeof(EffectVertex_unk)];
    sBuf = new ((MemoryTag)7, "", "", 0) void*[sMaxBuf];
    sStripCount = 0;
    sModelCount = 0;
    sVertPos = 0;
    sBufCount = 0;
    if (lbl_8087EFA8 != 0) {
        atn::MindowsFolder* group = lbl_8087EFA8->m04C->fn_8008937C("Effect");
        group->fn_8008771C("FadeNear", &sFadeNear, -1000.0f, 0.0f, 1.0f, 0, 0);
        group->fn_8008771C("FadeNearWidth", &sFadeNearWidth, 1.0f, 10000.0f, 1.0f, 0, 0);
    }
}

EffectStrip_unk::EffectStrip_unk()
    : mDepth(0.0f), mNext(0), mFlags(0), m0C(0), m10(0), mVerts(0), mCount(0), m38(0.0f), mScene(0) {}

EffectModelItem_unk::EffectModelItem_unk() : mDepth(0.0f), mNext(0), mFlags(0), mModel(0), m58(0) {}

// inferred: allocates `count` vertices of the ring buffer (0 if the frame is full)
extern "C" EffectVertex_unk* fn_80234C84(int count) {
    if (sVertPos + count >= sMaxVerts) {
        sVertPos = 0;
    }
    int used = sVertUsed + count;
    if (used >= sMaxVerts) {
        return 0;
    }
    EffectVertex_unk* v = &sVerts[sVertPos];
    sVertPos += count;
    sVertUsed = used;
    return v;
}

// inferred: sorts the items in `buckets` by depth between `near` and `far` (back to front); flag
// 0x10000 forces the last bucket, 0x20000 the first one
template <class T>
void SortByDepth_unk(T** buckets, T* items, unsigned int count, int bucketCount, float far, float near) {
    memset(buckets, 0, bucketCount * sizeof(T*));
    float range = far - near;
    if (0.0f == range) {
        range = 1.0f;
    }
    for (unsigned int i = 0; i < count; i++, items++) {
        int index;
        if (items->mFlags & 0x10000) {
            index = bucketCount - 1;
        } else if (items->mFlags & 0x20000) {
            index = 0;
        } else {
            float t = (items->mDepth - near) / range;
            t = (t < 0.0f) ? 0.0f : ((t > 1.0f) ? 1.0f : t);
            t = 1.0f - t;
            index = (int)(t * (bucketCount - 3)) + 1;
        }
        items->mNext = buckets[index];
        buckets[index] = items;
    }
}

extern "C" void fn_80236938(int count, EffectVertex_unk* verts, const float* color, const atn::Vector3* center,
                            int lit);

// inferred: functions of the renderer and the camera (automatic names)

// inferred: blend state of the renderer (bit fields set by fn_80234CD8, names invented)
struct EffectBlend_unk {
    unsigned int m0 : 1;
    unsigned int m1 : 3;
    unsigned int m4 : 8;
    unsigned int m12 : 1;
    unsigned int m13 : 3;
    unsigned int m16 : 3;
    unsigned int m19 : 1;
    unsigned int m20 : 1;
    unsigned int m21 : 1;
    unsigned int m22 : 3;
    unsigned int m25 : 3;
    unsigned int m28 : 4;
};

// inferred: the virtual functions of the models used here
struct EffectModelVt_unk {
    virtual ~EffectModelVt_unk();
    virtual void vf0C();
    virtual void vf10(atn::RenderManager* camera);
    virtual void vf14();
    virtual void vf18(atn::RenderManager* camera);
};

// inferred: name invented
inline bool IsFar_unk(atn::RenderManager* camera) {
    return !(camera->mCmds.mSize < 0x1000);
}

#define EFFECT_MAX(a, b) ((a) > (b) ? (a) : (b))

// inferred: length of an axis of a matrix
static inline float Mag_unk(const atn::Vector3& v) {
    return PSVECMag(&v);
}

static inline GXColor Black_unk() {
    GXColor c;
    c.r = 0;
    c.g = 0;
    c.b = 0;
    c.a = 0;
    return c;
}
// inferred: helpers of fn_80234CD8 (levels of inline from the stack and the registers of the original; names invented)
static inline float Axis_unk(const atn::Matrix3x4& m, int i) {
    atn::Vector3 v(m.m[0][i], m.m[1][i], m.m[2][i]);
    return PSVECMag(&v);
}
static inline atn::Vector3 ScaleOf_unk(const atn::Matrix3x4& m) {
    return atn::Vector3(Mag_unk(atn::Vector3(m.m[0][0], m.m[1][0], m.m[2][0])), Mag_unk(atn::Vector3(m.m[0][1], m.m[1][1], m.m[2][1])), Mag_unk(atn::Vector3(m.m[0][2], m.m[1][2], m.m[2][2])));
}
static inline float MaxScale_unk(const atn::Matrix3x4& m) {
    atn::Vector3 scale = ScaleOf_unk(m);
    return EFFECT_MAX(scale.x, EFFECT_MAX(scale.y, scale.z));
}
// inferred: render settings of an item
inline void SetItemRender_unk(unsigned int flags, const EffectStrip_unk* item) {
    EffectRender_unk* render = lbl_8087EEE0;
    render->fn_80076760(8, ((flags >> 7) & 1) ^ 1);
    render->fn_80076760(9, 2);
    render->fn_80076760(10, ((flags >> 3) & 1) ^ 1);
    int blend;
    switch (item->mFlags & 0x1F00) {
    case 0x100:
        blend = 1;
        break;
    case 0x200:
        blend = 2;
        break;
    case 0x800:
        blend = 3;
        break;
    case 0x400:
        blend = 4;
        break;
    case 0x1000:
        blend = 5;
        break;
    default:
        blend = 0;
        break;
    }
    lbl_8087EEE0->fn_80072914(blend);
    lbl_8087EEE0->fn_800763C0(0, (atn::Texture_unk*)(item->m0C));
}
// inferred: normal matrix and draw of a lit strip (two levels, as above; names invented)
static inline void LoadNormal_unk(const EffectStrip_unk* item) {
    atn::Matrix3x4 itemNrm;
    atn::Matrix3x4 itemInv = item->mMtx;
    PSMTXInverse(itemInv.m, itemInv.m);
    itemNrm = itemInv;
    PSMTXTranspose(itemNrm.m, itemNrm.m);
    GXLoadNrmMtxImm(itemNrm.m, 0);
}
static inline void DrawLit1_unk(const EffectStrip_unk* item) {
    int forceCenter;
    int useCenter;
    useCenter = 1;
    forceCenter = 0;
    if (atn::RenderManager::instance_->m2F8 == 4) {
        GXLoadPosMtxImm(item->mMtx.m, 0);
        LoadNormal_unk(item);
    }
    fn_80236938(item->mCount, item->mVerts, item->mColor,
                (forceCenter != 0 || useCenter != 0) ? &item->mCenter : 0, 1);
}
static inline void DrawLit_unk(const EffectStrip_unk* item) {
    DrawLit1_unk(item);
}


// inferred: draws the queued models, then the queued strips (deferred ones go to sBuf)
extern "C" void fn_80234CD8() {
    int restore;
    atn::Model* model;
    int i;
    EffectStrip_unk* strip;
    EffectModelItem_unk* item;
    if (sStripCount == 0 && sModelCount == 0) {
        return;
    }
    if (sModelCount != 0) {
        SortByDepth_unk((EffectModelItem_unk**)sBuckets, sModels, sModelCount, 0x400, sModelFar, sModelNear);
        lbl_8087EEE0->fn_80071E04();
        restore = 0;
        // inferred: a flag that nobody reads, written through a reference: the original loads instance_ again at 0x80234D7C
        // (lwz r3, instance_ after li r28, 1) although it is still in r3; ~35 natural forms share the load
        int far;
        int& flag = far;
        atn::RenderManager* view = atn::RenderManager::instance_;
        if (view->m954 != 0 && !IsFar_unk(view)) {
            flag = restore = 1;
        }
        fn_8008B964()->m954 = 0;
        for (i = 0x3FF; i >= 0; i--) {
            for (item = (EffectModelItem_unk*)sBuckets[i]; item != 0; item = item->mNext) {
                model = (atn::Model*)item->mModel;
                if (model == 0) {
                    continue;
                }
                model->fn_80094F14(item->m50, item->m54);
                *(atn::Matrix3x4*)model->mMtx.m = item->mMtx;
                model->m54 = MaxScale_unk(item->mMtx);
                model->CalcMatrixStack(0, atn::ModelNodeCallback_unk());
                model->mMtx.m38.m00 = item->mColor.r;
                model->mMtx.m38.m04 = item->mColor.g;
                model->mMtx.m38.m08 = item->mColor.b;
                model->mMtx.m38.m0C = item->mColor.a;
                unsigned int flags = item->mFlags;
                int blend;
                switch (flags & 0x1F00) {
                case 0x100:
                    blend = 0xD;
                    break;
                case 0x200:
                    blend = 9;
                    break;
                case 0x800:
                    blend = 0xA;
                    break;
                case 0x400:
                    blend = 0xB;
                    break;
                case 0x1000:
                    blend = 0xC;
                    break;
                default:
                    blend = 3;
                    break;
                }
                model->fn_80094D88(blend, (flags >> 2) & 1, ((flags >> 4) & 1) ^ 1, (flags >> 7) & 1, (flags >> 3) & 1);
                if (atn::RenderManager::instance_->m2F8 == 4) {
                    model->mFlags |= 0x1400;
                } else {
                    model->mFlags &= ~0x400;
                    model->mFlags &= ~0x1000;
                }
                *(int*)&model->m1DC = item->m58;
                ((EffectModelVt_unk*)model)->vf18(atn::RenderManager::instance_);
                ((EffectModelVt_unk*)model)->vf10(atn::RenderManager::instance_);
            }
        }
        atn::RenderManager::instance_->m954 = restore;
    }
    if (sStripCount == 0) {
        return;
    }
    EffectBlend_unk state;
    state.m0 = 0;
    state.m1 = 7;
    state.m4 = 0;
    state.m12 = 1;
    state.m13 = 4;
    state.m16 = 5;
    state.m19 = 1;
    state.m20 = 0;
    state.m21 = 1;
    state.m22 = 2;
    state.m25 = 7;
    lbl_8087EEE0->fn_80076A28(
        reinterpret_cast<const atn::GXStateBits_unk*>(&state)); // inferred: EffectBlend_unk is set as fields of its own
    lbl_8087EEE0->fn_80076760(6, 0);
    EffectRender_unk* render = lbl_8087EEE0;
    render->fn_80076760(4, 4);
    render->fn_80076760(5, 5);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevColorIn(0, 0xF, 8, 0xA, 0xF);
    GXSetTevAlphaIn(0, 7, 4, 5, 7);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevKColorSel(0, 0xC);
    GXSetTevKAlphaSel(0, 0x1C);
    GXSetTevDirect(0);
    GXSetTevOrder(1, 1, 1, 4);
    GXSetTevColorIn(1, 0xF, 0, 0xC, 0xF);
    GXSetTevAlphaIn(1, 7, 0, 4, 7);
    GXSetTevColorOp(1, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
    GXSetTevKColorSel(1, 0xC);
    GXSetTevKAlphaSel(1, 0x1C);
    GXSetTevDirect(1);
    GXSetTevSwapModeTable(1, 0, 0, 0, 0);
    GXSetTevSwapMode(1, 0, 1);
    GXSetChanAmbColor(4, Black_unk());
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(1, 1, 4, 0x3C, 0, 0x7D);
    atn::Matrix3x4 view = atn::RenderManager::instance_->mCamera.mView;
    GXLoadPosMtxImm(view.m, 0);
    GXSetCurrentMtx(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xD, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    GXLightObj light;
    atn::RenderManager::instance_->mScene->GetLight(0)->fn_80079994(&light, view.m);
    GXLoadLightObjImm(&light, 1);
    atn::Matrix3x4 nrm;
    atn::Matrix3x4 inv = view;
    PSMTXInverse(inv.m, inv.m);
    nrm = inv;
    PSMTXTranspose(nrm.m, nrm.m);
    GXLoadNrmMtxImm(nrm.m, 0);
    SortByDepth_unk((EffectStrip_unk**)sBuckets, sStrips, sStripCount, 0x400, sStripFar, sStripNear);
    int lit = 0;
    int twoStages = 0;
    for (int j = 0x3FF; j >= 0; j--) {
        for (strip = (EffectStrip_unk*)sBuckets[j]; strip != 0; strip = strip->mNext) {
            if ((strip->mFlags & 0x40000) == 0x40000 || (strip->mFlags & 0x80000) == 0x80000) {
                if (sBufCount < sMaxBuf) {
                    sBuf[sBufCount] = strip;
                    sBufCount++;
                }
                continue;
            }
            if ((strip->mFlags & 4) == 4) {
                if (lit != 0) {
                    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
                    GXClearVtxDesc();
                    GXSetVtxDesc(9, 1);
                    GXSetVtxDesc(0xD, 1);
                    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
                    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
                    lit = 0;
                }
                if ((strip->mFlags & 0x200000) == 0x200000) {
                    if (twoStages == 0) {
                        GXSetNumTevStages(2);
                        GXSetNumTexGens(2);
                        twoStages = 1;
                    }
                } else if (twoStages != 0) {
                    GXSetNumTevStages(1);
                    GXSetNumTexGens(1);
                    twoStages = 0;
                }
                SetItemRender_unk(strip->mFlags, strip);
                if ((strip->mFlags & 0x200000) == 0x200000 && strip->m10 != 0) {
                    lbl_8087EEE0->fn_800763C0(1, (atn::Texture_unk*)(strip->m10));
                }
                if (atn::RenderManager::instance_->m2F8 == 4) {
                    GXLoadPosMtxImm(strip->mMtx.m, 0);
                }
                fn_80236938(strip->mCount, strip->mVerts, strip->mColor, 0, 0);
            } else {
                if (lit == 0) {
                    GXSetChanCtrl(0, 1, 0, 0, 1, 2, 2);
                    GXSetChanCtrl(2, 0, 0, 0, 0, 0, 2);
                    GXClearVtxDesc();
                    GXSetVtxDesc(9, 1);
                    GXSetVtxDesc(0xA, 1);
                    GXSetVtxDesc(0xD, 1);
                    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
                    GXSetVtxAttrFmt(0, 0xA, 0, 4, 0);
                    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
                    lit = 1;
                }
                SetItemRender_unk(strip->mFlags, strip);
                if ((strip->mFlags & 0x200000) == 0x200000 && strip->m10 != 0) {
                    lbl_8087EEE0->fn_800763C0(1, (atn::Texture_unk*)(strip->m10));
                }
                DrawLit_unk(strip);
            }
            if ((strip->mFlags & 0x10) == 0x10) {
                atn::RenderManager::instance_->fn_800C06B0(&strip->mScene->mFog);
            } else {
                atn::RenderManager::instance_->fn_800C08B0();
            }
        }
    }
    GXSetTevSwapMode(1, 0, 0);
}

// inferred: color from four floats in [0, 1]
inline GXColor ToGXColor_unk(const float* color) {
    GXColor c;
    c.r = (int)(255.0f * color[0]);
    c.g = (int)(255.0f * color[1]);
    c.b = (int)(255.0f * color[2]);
    c.a = (int)(255.0f * color[3]);
    return c;
}

extern "C" {
void GXSetIndTexMtx(int id, const float mtx[2][3], signed char scaleExp);
void GXSetTevIndWarp(int stage, int indStage, unsigned char signedOffset, unsigned char replaceMode, int matrixSel);
void GXSetIndTexOrder(int indStage, int texCoord, int texMap);
void GXSetIndTexCoordScale(int indStage, int scaleS, int scaleT);
}

// inferred: the flags of a queued strip by an accessor (its register follows the device in the original); name invented
static inline unsigned int FlagsOf_unk(const EffectStrip_unk* item) {
    return item->mFlags;
}

// inferred: transparent black by value (its stack slot is the one of a temporary); name invented

// inferred: four weights as a temporary (stack slot below the screen positions); name invented
struct Weight4_unk {
    Weight4_unk(float a, float b, float c, float d) {
        m[0] = a;
        m[1] = b;
        m[2] = c;
        m[3] = d;
    }
    float m[4];
};

// inferred: empties the sort lists; a plain function, inlined in fn_802368B0 (the linker drops the copy): its 999999.0f
// and -999999.0f are in the pool before the constants of fn_80235BF8; name invented
void ResetSort_unk() {
    sStripCount = 0;
    sModelCount = 0;
    sVertUsed = 0;
    sStripNear = 999999.0f;
    sStripFar = -999999.0f;
    sModelNear = 999999.0f;
    sModelFar = -999999.0f;
}

// inferred: draws the deferred strips of sBuf: 0x40000 with an indirect texture (heat haze), 0x80000
// with seven texture coordinates towards the screen position of the center (radial blur)
extern "C" void fn_80235BF8() {
    if (sBufCount == 0) {
        return;
    }
    lbl_8087EEE0->fn_80072914(0);
    atn::RenderManager::instance_->fn_800C0508(0);
    GXSetNumChans(1);
    GXSetNumTexGens(2);
    GXSetNumTevStages(1);
    GXSetNumIndStages(1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevColorIn(0, 0xF, 8, 0xC, 0xF);
    GXSetTevAlphaIn(0, 7, 4, 5, 7);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevKColorSel(0, 0xC);
    GXSetTevKAlphaSel(0, 0x1C);
    GXSetTevIndWarp(0, 0, 1, 0, 1);
    GXSetIndTexOrder(0, 1, 1);
    GXSetIndTexCoordScale(0, 0, 0);
    GXSetTevOrder(1, 1, 2, 4);
    GXSetTevColorIn(1, 0xF, 0, 0xC, 0xF);
    GXSetTevAlphaIn(1, 7, 0, 4, 7);
    GXSetTevColorOp(1, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
    GXSetTevKColorSel(1, 0xC);
    GXSetTevKAlphaSel(1, 0x1C);
    GXSetTevDirect(1);
    GXSetTevSwapModeTable(1, 0, 0, 0, 0);
    GXSetTevSwapMode(1, 0, 1);
    GXSetChanAmbColor(4, Black_unk());
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(1, 1, 5, 0x3C, 0, 0x7D);
    GXLoadPosMtxImm(atn::RenderManager::instance_->mCamera.mView.m, 0);
    GXSetCurrentMtx(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xD, 1);
    GXSetVtxDesc(0xE, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xE, 1, 4, 0);
    lbl_8087EEE0->fn_800763C0(0, (atn::Texture_unk*)(&atn::RenderManager::instance_->m74C));
    float width = (float)lbl_8087EEE0->mWidth;
    float height = (float)lbl_8087EEE0->mHeight;
    // inferred: indirect matrix of the heat haze (scaled by the first colour component)
    float mtx[2][3] = {{0.5f, 0.0f, 0.0f}, {0.0f, 0.5f, 0.0f}};
    for (int i = 0; i < sBufCount; i++) {
        EffectStrip_unk* item = (EffectStrip_unk*)sBuf[i];
        unsigned int flags = FlagsOf_unk(item);
        EffectVertex_unk* v = item->mVerts;
        if ((flags & 0x40000) != 0x40000) {
            continue;
        }
        EffectRender_unk* render = lbl_8087EEE0;
        render->fn_80076760(8, ((flags >> 7) & 1) ^ 1);
        render->fn_80076760(9, 2);
        render->fn_80076760(10, ((flags >> 3) & 1) ^ 1);
        lbl_8087EEE0->fn_800763C0(1, (atn::Texture_unk*)(item->m0C));
        if ((item->mFlags & 0x200000) == 0x200000 && item->m10 != 0) {
            lbl_8087EEE0->fn_800763C0(2, (atn::Texture_unk*)(item->m10));
            GXSetNumTevStages(2);
        } else {
            GXSetNumTevStages(1);
        }
        GXSetChanMatColor(4, ToGXColor_unk(item->mColor));
        mtx[0][0] = 0.2f * item->mColor[0];
        mtx[1][1] = 0.2f * item->mColor[0];
        GXSetIndTexMtx(1, mtx, 1);
        lbl_8087EEE0->fn_800761A8();
        GXBegin(0x98, 0, item->mCount);
        for (int j = 0; j < item->mCount; j++, v++) {
            atn::Vector3 screen =
                atn::RenderManager::instance_->GetScreenPosition(atn::Vector3(v->mPos.x, v->mPos.y, v->mPos.z));
            GXPosition3f32(v->mPos.x, v->mPos.y, v->mPos.z);
            GXTexCoord2f32(screen.x / width, screen.y / height);
            GXTexCoord2f32(v->u, v->v);
        }
    }
    GXSetTevSwapMode(1, 0, 0);
    GXSetNumChans(1);
    GXSetNumTexGens(8);
    GXSetNumTevStages(8);
    GXSetNumIndStages(0);
    GXSetTevOrder(0, 0, 1, 4);
    GXSetTevColorIn(0, 0xF, 0xF, 0xF, 0xF);
    GXSetTevAlphaIn(0, 7, 4, 5, 7);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevKColorSel(0, 0x10);
    GXSetTevDirect(0);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetTevSwapModeTable(1, 0, 0, 0, 0);
    GXSetTevSwapMode(0, 0, 1);
    for (int k = 0; k < 7; k++) {
        GXSetTevOrder(k + 1, k + 1, 0, 0xFF);
        GXSetTevColorIn(k + 1, 0xF, 8, 0xE, 0);
        GXSetTevAlphaIn(k + 1, 7, 7, 7, 0);
        GXSetTevColorOp(k + 1, 0, 0, 0, 1, 0);
        GXSetTevAlphaOp(k + 1, 0, 0, 0, 1, 0);
        GXSetTevKColorSel(k + 1, 0x10);
        GXSetTevDirect(k + 1);
        GXSetTexCoordGen2(k + 1, 1, k + 5, 0x3C, 0, 0x7D);
    }
    GXSetTevKColor(0, ToGXColor_unk(Weight4_unk(0.14285715f, 0.0f, 0.0f, 0.0f).m));
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xD, 1);
    for (int k = 0; k < 7; k++) {
        GXSetVtxDesc(k + 0xE, 1);
    }
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    for (int k = 0; k < 7; k++) {
        GXSetVtxAttrFmt(0, k + 0xE, 1, 4, 0);
    }
    for (int i = 0; i < sBufCount; i++) {
        EffectStrip_unk* item = (EffectStrip_unk*)sBuf[i];
        unsigned int flags = FlagsOf_unk(item);
        EffectVertex_unk* v = item->mVerts;
        if ((flags & 0x80000) != 0x80000) {
            continue;
        }
        EffectRender_unk* render = lbl_8087EEE0;
        render->fn_80076760(8, ((flags >> 7) & 1) ^ 1);
        render->fn_80076760(9, 2);
        render->fn_80076760(10, ((flags >> 3) & 1) ^ 1);
        GXSetChanMatColor(4, ToGXColor_unk(item->mColor));
        lbl_8087EEE0->fn_800763C0(1, (atn::Texture_unk*)(item->m10 != 0 ? item->m10 : item->m0C));
        atn::Vector3 c3 = atn::RenderManager::instance_->GetScreenPosition(item->mCenter);
        atn::Vector2_unk center(c3.x / width, c3.y / height);
        lbl_8087EEE0->fn_800761A8();
        GXBegin(0x98, 0, item->mCount);
        for (int j = 0; j < item->mCount; v++, j++) {
            atn::Vector3 s3 =
                atn::RenderManager::instance_->GetScreenPosition(atn::Vector3(v->mPos.x, v->mPos.y, v->mPos.z));
            atn::Vector2_unk screen(s3.x / width, s3.y / height);
            atn::Vector2_unk step = (center - screen) * item->mColor[0] * 0.14285715f;
            GXPosition3f32(v->mPos.x, v->mPos.y, v->mPos.z);
            GXTexCoord2f32(v->u, v->v);
            for (int k = 0; k < 7; k++) {
                GXTexCoord2f32(screen.x + step.x * k, screen.y + step.y * k);
            }
        }
    }
    GXSetTevSwapMode(0, 0, 0);
    sBufCount = 0;
}

// inferred: update
void EffectSystem_unk::fn_8023686C(float rate) {
    fn_8022D078(rate);
    fn_802380D4(rate);
}

// inferred: draw: queues the primitives of the effects, then draws them sorted
void EffectSystem_unk::fn_802368B0(void* arg) {
    lbl_8087EEE0->fn_80072914(0);
    ResetSort_unk();
    fn_8022D478((int)arg);
    fn_80234CD8();
    fn_80235BF8();
    lbl_8087EEE0->fn_80072914(0);
}


// inferred: copies `v` into `d` and normalizes it (the temporary of `v` stays in the caller: stack
// slots of the original); name invented
inline void NormalizeTo_unk(atn::Vector3& d, const atn::Vector3& v) {
    d = v;
    PSVECNormalize(&d, &d);
}

// inferred: draws a strip; with `lit` the normals point halfway between the center and the camera.
// The position and the texture coordinates are written to the FIFO one by one (each load after the
// previous store in the original); the camera position is copied with __VecCopy (source address first)
extern "C" void fn_80236938(int count, EffectVertex_unk* verts, const float* color, const atn::Vector3* center,
                            int lit) {
    atn::Vector3 eye;
    if (lit != 0) {
        __VecCopy(&eye.x, &atn::RenderManager::instance_->mCamera.mPos.x);
    }
    GXSetChanMatColor(4, ToGXColor_unk(color));
    lbl_8087EEE0->fn_800761A8();
    GXBegin(0x98, 0, count);
    for (int i = 0; i < count; i++) {
        float x = verts[i].mPos.x;
        GXWGFifo.f = x;
        float y = verts[i].mPos.y;
        GXWGFifo.f = y;
        float z = verts[i].mPos.z;
        GXWGFifo.f = z;
        if (lit != 0) {
            atn::Vector3 pos(x, y, z);
            atn::Vector3 toCenter;
            NormalizeTo_unk(toCenter, pos - *center);
            atn::Vector3 toEye;
            NormalizeTo_unk(toEye, eye - pos);
            atn::Vector3 normal;
            NormalizeTo_unk(normal, toCenter + toEye);
            GXNormal3f32(normal.x, normal.y, normal.z);
        }
        GXWGFifo.f = verts[i].u;
        GXWGFifo.f = verts[i].v;
    }
}

// inferred: near fade of an item at depth `depth` (flag 0x800000 makes the fade distance 6 times longer,
// 0x400000 enables it)
inline float GetFadeNear_unk(unsigned int flags) {
    if ((flags & 0x800000) == 0x800000) {
        return 6.0f * sFadeNear;
    }
    return sFadeNear;
}

// inferred: queues a strip of `count` vertices
extern "C" void fn_80236B84(int count, EffectVertex_unk* verts, void* a, void* b, const float* color,
                            unsigned int flags, int useCenter, const atn::Matrix3x4* view, float f, atn::Scene* scene) {
    if (sStripCount >= sMaxStrips) {
        return;
    }
    atn::Vector3 viewPos(0.0f, 0.0f, 0.0f);
    float depth = 999999.0f;
    atn::Vector3 center(0.0f, 0.0f, 0.0f);
    for (int i = 0; i < count; i++) {
        center.x += verts[i].mPos.x;
        center.y += verts[i].mPos.y;
        center.z += verts[i].mPos.z;
    }
    center.x /= count;
    center.y /= count;
    center.z /= count;
    if (useCenter != 0) {
        atn::Vector3 p = center;
        PSMTXMultVec(view->m, &p, &p);
        viewPos.Assign_unk(p);
        depth = p.z;
    } else {
        for (int i = 0; i < count; i++) {
            atn::Vector3 p = verts[i].mPos;
            PSMTXMultVec(view->m, &p, &p);
            viewPos.Assign_unk(p);
            if (viewPos.z < depth) {
                depth = viewPos.z;
            }
        }
    }
    float fadeNear = GetFadeNear_unk(flags);
    if ((flags & 0x400000) == 0x400000 && depth >= fadeNear) {
        return;
    }
    EffectStrip_unk* s = &sStrips[sStripCount];
    s->mDepth = depth;
    s->mNext = 0;
    s->m0C = a;
    s->m10 = b;
    s->mVerts = verts;
    s->mFlags = flags;
    s->mCount = count;
    s->mColor[0] = color[0];
    s->mColor[1] = color[1];
    s->mColor[2] = color[2];
    s->mColor[3] = color[3];
    if ((flags & 0x400000) == 0x400000) {
        float alpha = -(depth - fadeNear) / sFadeNearWidth;
        float k = (1.0f < alpha) ? 1.0f : alpha;
        s->mColor[3] = color[3] * k;
    }
    s->mCenter = center;
    s->m38 = f;
    s->mMtx = *view;
    s->mScene = scene;
    if (sStripNear > depth) {
        sStripNear = depth;
    }
    if (sStripFar < depth) {
        sStripFar = depth;
    }
    sStripCount++;
}

// inferred: queues a model with the matrix `mtx`
extern "C" void fn_80236FFC(const atn::Matrix3x4* mtx, void* model, const float* color, unsigned int flags,
                            const float* uv, const atn::Matrix3x4* view, int arg) {
    if (sModelCount >= sMaxModels) {
        return;
    }
    atn::Vector3 p = mtx->GetTrans_unk();
    PSMTXMultVec(view->m, &p, &p);
    float depth = p.z;
    float fadeNear = GetFadeNear_unk(flags);
    if ((flags & 0x400000) == 0x400000 && depth >= fadeNear) {
        return;
    }
    EffectModelItem_unk* m = &sModels[sModelCount];
    m->mDepth = depth;
    m->mNext = 0;
    m->mModel = model;
    m->mMtx = *mtx;
    m->mColor.r = color[0];
    m->mColor.g = color[1];
    m->mColor.b = color[2];
    m->mColor.a = color[3];
    if ((flags & 0x400000) == 0x400000) {
        float alpha = -(depth - fadeNear) / sFadeNearWidth;
        float k = (1.0f < alpha) ? 1.0f : alpha;
        m->mColor.a = color[3] * k;
    }
    m->mFlags = flags;
    m->m50 = uv[0];
    m->m54 = uv[1];
    m->m58 = arg;
    if (sModelNear > depth) {
        sModelNear = depth;
    }
    if (sModelFar < depth) {
        sModelFar = depth;
    }
    sModelCount++;
}
