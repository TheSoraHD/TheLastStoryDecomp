#include "atn/LH_Model.h"
#include "atn/GraphicsDevice.h"
#include "atn/Camera_unk.h"
#include "atn/GXDecl.h"
#include "atn/MemoryManager.h"
#include "atn/Memory.h"
#include "math/Vec.h"
#include "macros.h"
#include "atn/DrawHelper.h"
#include "atn/RenderManager.h"
#include "atn/AABB_unk.h"
#include "atn/Color.h"
#include "atn/Layer3D.h"
#include "atn/RenderSetting_unk.h"
#include "atn/QuantS16_unk.h"

extern "C" int memcmp(const void* a, const void* b, unsigned long n);
extern "C" unsigned int GXGetTexBufferSize(unsigned short width, unsigned short height, unsigned int format,
                                           unsigned char mipmap, unsigned char maxLod);

// inferred: aligned array allocation (size, align, heap, name, file, line)
extern "C" void* fn_800848B4(unsigned long size, int align, int heap, const char* name, const char* file, int line);

extern "C" atn::GraphicsDevice_unk* lbl_8087EEE0;
extern "C" void fn_800C0D4C(void* data, int arg1, int w, int h); // inferred: flushes a texture

extern "C" atn::RenderConfig* lbl_8087EFA8; // inferred: render settings (atn/RenderSetting_unk.h)


// inferred: identity matrix (.bss)
extern "C" Mtx lbl_807C7060;

namespace atn {

// inferred: node of the occluder tree (0x28 bytes)
struct OccNode_unk {
    float mBox[6];       // 0x00: inferred: bounding box
    short mChild[4];     // 0x18
    unsigned short m20;  // 0x20: inferred: first triangle when fully visible
    unsigned short m22;  // 0x22: inferred: triangle count when fully visible
    unsigned short m24;  // 0x24: inferred: first triangle when partially visible
    unsigned short m26;  // 0x26: inferred: triangle count when partially visible
};

// inferred: occluder tree of a model
struct OccTree_unk {
    unsigned char m00[0x14];
    OccNode_unk* mNodes;      // 0x14
    unsigned char m18[4];
    unsigned short* mIndices; // 0x1C
    unsigned char m20[4];
    int m24;                  // 0x24: inferred: vertex format (-1: 4 floats per vertex)
    void* m28;                // 0x28: inferred: vertices
};

// inferred: occluder mesh of a model and its material chain (names invented)
struct OccFormat_unk {
    unsigned char m00[0xC];
    int m0C;
    unsigned char m10[4];
    int m14;
};
struct OccVtx_unk {
    unsigned char m00[0x1C];
    OccFormat_unk* m1C;
};
struct OccShape_unk {
    unsigned char m00[0x14];
    OccVtx_unk* m14;
    unsigned char m18[4];
    void* m1C;
};
struct OccShapes_unk {
    unsigned char m00[0x2C];
    OccShape_unk** m2C;
};
struct OccMesh_unk {
    unsigned char m00[0x14];
    int mMtx;                  // 0x14
    int mShape;                // 0x18
    int mCount;                // 0x1C
    unsigned short* mIndices;  // 0x20
};
struct OccMeshList_unk {
    unsigned char m00[0x10];
    int mCount;            // 0x10
    OccMesh_unk** mMeshes; // 0x14
};
// inferred: render object (RenderObj_unk of atn/Layer3D.h) of the occluder models
struct OccModel_unk : public RenderObj_unk {
    unsigned char m004[0x3C - 0x4];
    Mtx* mMtx;              // 0x3C
    unsigned char m040[0x164 - 0x40];
    atn::LH_Model m164;     // 0x164: inferred: atn::Model::mLods[0].mHandle (its occluder data)
    OccShapes_unk* m16C;
};


} // namespace atn
#include "atn/LayerOcclusionCPU.h"
namespace atn {

} // namespace atn

// inferred: clips the polygon `in` (count vertices) by `plane` into `out` (see the definition)
extern "C" void fn_800B4390(const Plane_unk* plane, const atn::Vector3* in, int count, atn::Vector3* out,
                            int* outCount);
// inferred: draws the triangles of an occluder (see the definition)

// inferred: std::min
template <class T>
inline const T& Min_unk(const T& a, const T& b) {
    return b < a ? b : a;
}

// inferred: function without callers that the linker removes: in the original the .sdata2 of the file
// starts with 0.5f, 255.0f, 0.0f, 1.0f (before the constants of the constructor), the constants of a color
// conversion placed before fn_800B3978; it recreates that order (name and body invented)
extern "C" void LayerOcclusionPool_unk(float* out) {
    out[0] = 0.5f;
    out[1] = 255.0f;
    out[2] = 0.0f;
    out[3] = 1.0f;
}

// inferred: halves a buffer, keeping the nearest of each 2x2 block
static void fn_800B3978(float* dst, const float* src, int w, int h) {
    int halfW = w / 2;
    int halfH = h / 2;
    for (int y = 0; y < halfH; y++) {
        float* d = &dst[y * halfW];
        for (int x = 0; x < halfW; x++) {
            float a = src[w * (y * 2) + x * 2];
            float b = src[w * (y * 2) + x * 2 + 1];
            float c = src[w * (y * 2 + 1) + x * 2];
            float e = src[w * (y * 2 + 1) + x * 2 + 1];
            float m = a;
            m = Min_unk(m, b);
            m = Min_unk(m, c);
            m = Min_unk(m, e);
            *d++ = m;
        }
    }
}

// Note on the constants: the original .sdata2 starts with 0.5f, 255.0f and 0.0f before the 1.0f
// used by the constructor (the first function that loads a constant). They come from a function placed
// before the constructor and removed by the linker, recreated as LayerOcclusionPool_unk: the .sdata2 is
// now 0.5f, 255.0f, 0.0f, 1.0f, 16.0f, 32.0f, 128.0f as in the original.
// inferred: screen positions of the last 16 vertices (cache of fn_800B47AC, slot = index % 16; built
// by the __sinit at 0x800B6684) and the index of each slot (0xFFFF: empty)
atn::Vector3 lbl_807C74A0[16];
unsigned short lbl_807C7560[16];
// inferred: (0, 1) pair loaded by fn_800B4390: 0 is the threshold of the plane side (the 1 is loaded
// with it and not used; the w of the vertices comes from psq_l)
extern "C" float lbl_807790A8[2] = {0.0f, 1.0f};
static bool sTexReady;
static unsigned char* sTexData;
static GXTexObj sTexObj;

namespace atn {

LayerOcclusionCPU::LayerOcclusionCPU() : IRenderLayer("OcclusionCPU") {
    m2C = 0;
    for (int i = 0; i < 5; i++) {
        int n = 32 >> i;
        n *= n;
        mBuffers[i] = (float*)fn_800848B4(n * 4, 0x20, 6, "", "", 0);
        for (int j = 0; j < n; j++) {
            mBuffers[i][j] = 1.0f;
        }
    }
}

LayerOcclusionCPU::~LayerOcclusionCPU() {
    for (int i = 0; i < 5; i++) {
        delete[] mBuffers[i];
    }
}

// inferred: draws the occlusion tree from its root (name invented; the view volume comes by reference: registers of
// the tree walk inlined in vf14)
static inline void DrawTree_unk(LayerOcclusionCPU* self, const OccTree_unk* tree, void* const& frustum) {
    self->fn_800B448C(tree, frustum, 0);
}

void LayerOcclusionCPU::vf14(void* arg) {
    OccMeshList_unk* meshes;
    for (RenderNode_unk* node = (RenderNode_unk*)arg; node != 0; node = node->mNext) {
        if (node->mObj->vf0C() == 0) {
            OccModel_unk* model = static_cast<OccModel_unk*>(node->mObj);
            meshes = static_cast<OccMeshList_unk*>(model->m164.fn_80476194());
            const OccTree_unk* tree = static_cast<const OccTree_unk*>(model->m164.fn_804761B0());
            if (meshes != 0) {
                fn_800B4694(model, meshes);
            } else if (tree != 0) {
                DrawTree_unk(this, tree, &atn::RenderManager::instance_->mCamera.mFrustum);
            }
            m2C = 1;
        }
    }
}

// 100% in objdiff; the .sdata2 offset of 1.0f differs (see the note on the constants)
void LayerOcclusionCPU::vf10(void* arg) {
    if (arg != 0) {
        return;
    }
    for (int i = 0; i < 5; i++) {
        int n = 32 >> i;
        n *= n;
        for (int j = 0; j < n; j++) {
            mBuffers[i][j] = 1.0f;
        }
    }
}

// 100% in objdiff; the .sdata2 offset of 1.0f differs (see the note on the constants)
void LayerOcclusionCPU::vf1C() {
    float* buf = mBuffers[0];
    for (int i = 0; i < 32 * 32; i++) {
        buf[i] = 1.0f;
    }
    lbl_8087EEE0->fn_80075F58(0, 0, 32, 32);
    m2C = 0;
}

void LayerOcclusionCPU::vf20() {
    for (int i = 0; i < 4; i++) {
        int size = 32 >> i;
        fn_800B3978(mBuffers[i + 1], mBuffers[i], size, size);
    }
    lbl_8087EEE0->fn_80075DEC();
    if (lbl_8087EFA8->m1DC != 0) {
        if (!sTexReady) {
            unsigned int size = GXGetTexBufferSize(32, 32, 1, 0, 0);
            sTexData = (unsigned char*)atn::MemoryManager::Instance()->AllocFromMem2(size, 0x20, (MemoryTag)6, "", "", 0, 0);
            GXInitTexObj(&sTexObj, sTexData, 32, 32, 1, 0, 0, 0);
            GXInitTexObjLOD(&sTexObj, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
            sTexReady = true;
        }
        unsigned char* tex = sTexData;
        float* buf = mBuffers[0];
        for (int y = 0; y < 32; y++) {
            unsigned char* dst = tex + y * 32;
            for (int x = 0; x < 32; x++) {
                float v = buf[y * 32 + x];
                int c = (int)(255.0f * v);
                if (v == 1.0f) {
                    c = 0;
                }
                *dst++ = c;
            }
        }
        fn_800C0D4C(sTexData, 1, 32, 32);
        lbl_8087EEB0->fn_8005DF90(-1, &sTexObj, 0, 16.0f, 32.0f, 0.0f, 128.0f, 128.0f);
    }
}

// inferred: Sutherland-Hodgman step: clips the convex polygon `in` (count vertices) by `plane` and
// writes the part on the negative side of the plane (n.p + d < 0) to `out` and its vertex count to
// `outCount`. Handwritten paired-single assembly (asm approved 2026-12-11). Equivalent C (the port keeps
// it): d(p) = -(n.p + d); for each edge (prev, cur), cur = in[0] after the last vertex: if
// (0 < d(prev)) != (0 < d(cur)) write prev + (cur - prev) * d(prev) / (d(prev) - d(cur)); if 0 < d(cur)
// write cur; *outCount = number written. The original takes the reciprocal with fres (estimate) and its
// ctr loop runs count times.
extern "C" asm void fn_800B4390(register const Plane_unk* plane, register const atn::Vector3* in,
                                register int count, register atn::Vector3* out, register int* outCount) {
    nofralloc
    stwu r1, -0x10(r1)
    mfcr r0
    lis r8, lbl_807790A8@ha
    stw r0, 0xc(r1)
    addi r8, r8, lbl_807790A8@l
    li r9, 0
    mtctr r5
    subi r5, r5, 1
    psq_l f8, 0x0(r8), 0, 0
    psq_l f0, 0x0(r3), 0, 0
    psq_l f1, 0x8(r3), 0, 0
    ps_neg f0, f0
    ps_neg f1, f1
    psq_l f2, 0x0(r4), 0, 0
    psq_l f3, 0x8(r4), 1, 0
    addi r3, r4, 0xc
    ps_mul f9, f2, f0
    ps_madd f10, f3, f1, f9
    ps_sum0 f6, f10, f10, f10
    ps_cmpo0 cr0, f8, f6
loop:
    psq_l f4, 0x0(r3), 0, 0
    psq_l f5, 0x8(r3), 1, 0
    ps_mul f9, f4, f0
    ps_madd f10, f5, f1, f9
    ps_sum0 f7, f10, f10, f10
    ps_cmpo0 cr1, f8, f7
    addi r3, r3, 0xc
    blt prev_in
    blt cr1, cross
next:
    ps_mr f2, f4
    ps_mr f3, f5
    ps_mr f6, f7
    mcrf cr0, cr1
    subi r5, r5, 1
    cmpwi cr2, r5, 0
    bne cr2, no_wrap
    mr r3, r4
no_wrap:
    bdnz loop
    b done
prev_in:
    blt cr1, cur_in
cross:
    fsub f10, f6, f7
    fres f9, f10
    fmul f6, f9, f6
    ps_sub f9, f4, f2
    ps_sub f10, f5, f3
    ps_madds0 f9, f9, f6, f2
    ps_madds0 f10, f10, f6, f3
    psq_st f9, 0x0(r6), 0, 0
    stfs f10, 0x8(r6)
    addi r6, r6, 0xc
    addi r9, r9, 1
    blt cr1, cur_in
    b next
cur_in:
    addi r9, r9, 1
    psq_st f4, 0x0(r6), 0, 0
    stfs f5, 0x8(r6)
    addi r6, r6, 0xc
    b next
done:
    stw r9, 0x0(r7)
    lwz r12, 0xc(r1)
    mtcrf 255, r12
    addi r1, r1, 0x10
    blr
}

void LayerOcclusionCPU::fn_800B448C(const OccTree_unk* tree, void* frustum, int index) {
    OccNode_unk* node = &tree->mNodes[index];
    int result = ((const Frustum_unk*)frustum)->fn_800500FC((const atn::Vector3*)node);
    if (result == 2) {
        fn_800B47AC(&tree->mIndices[node->m20 * 3], node->m22 * 3, tree->m24 == -1 ? 4 : 1, tree->m24, tree->m28, 0, 0);
    } else if (result == 1) {
        fn_800B47AC(&tree->mIndices[node->m24 * 3], node->m26 * 3, tree->m24 == -1 ? 4 : 1, tree->m24, tree->m28, 1, 0);
        for (int i = 0; i < 4; i++) {
            if (node->mChild[i] != -1) {
                fn_800B448C(tree, frustum, node->mChild[i]);
            }
        }
    }
}

// inferred: draws one mesh with the vertex format of its shape; the matrix is dropped when it is
// the identity (name invented). The original evaluates the matrix argument after all the others.
static inline void DrawOccMesh_unk(LayerOcclusionCPU* self, const unsigned short* indices, int count,
                                   OccFormat_unk* format, void* data, int identity, Mtx* mtx) {
    self->fn_800B47AC(indices, count, format->m0C, format->m14, data, 1, identity ? 0 : mtx);
}

// called with bl from vf14 (MWCC inlines it there once the draw goes through DrawOccMesh_unk)
__declspec(noinline) void LayerOcclusionCPU::fn_800B4694(OccModel_unk* model, OccMeshList_unk* list) {
    Mtx mtx;
    for (int i = 0; i < list->mCount; i++) {
        OccMesh_unk* mesh = list->mMeshes[i];
        Mtx* src;
        if (mesh->mMtx < 0) {
            src = 0;
        } else {
            src = &model->mMtx[mesh->mMtx];
        }
        __MtxCopy(mtx, *src);
        int identity = memcmp(mtx, lbl_807C7060, sizeof(Mtx)) == 0;
        OccShape_unk* shape = model->m16C->m2C[mesh->mShape];
        DrawOccMesh_unk(this, mesh->mIndices, mesh->mCount, shape->m14->m1C, shape->m1C, identity, &mtx);
    }
}


} // namespace atn

extern "C" float PSVECDotProduct(const atn::Vector3* a, const atn::Vector3* b);


// inferred: vertex of an occluder mesh stored as three s16 with `frac` fractional bits, loaded with
// psq_l through GQR6
inline void LoadS16Vtx_unk(atn::Vector3& v, const short* p) {
    v.x = LoadS16Q6_unk(&p[0]);
    v.y = LoadS16Q6_unk(&p[1]);
    v.z = LoadS16Q6_unk(&p[2]);
}

// inferred: dot product of the normal of the triangle (v0, v1, v2) and the vector from the camera to v0;
// negative when the triangle faces away (name invented; its locals go with the temporaries)
static inline float FacingDot_unk(const atn::Vector3& v0, const atn::Vector3& v1, const atn::Vector3& v2, const atn::Vector3& cam) {
    atn::Vector3 eye = v0 - cam;
    atn::Vector3 e1 = v1 - v0;
    atn::Vector3 e2 = v2 - v0;
    atn::Vector3 normal;
    PSVECCrossProduct(&e1, &e2, &normal);
    return PSVECDotProduct(&normal, &eye);
}

// inferred: draws `count` / 3 triangles of an occluder into the occlusion buffer. type 4: vertices of
// three floats; type 1: three s16 with `frac` fractional bits. Each triangle is transformed by `mtx`
// (if any); the ones facing away from the camera are skipped (green debug lines). The others are
// clipped by the six planes of the frustum (clip != 0) or go through a cache of 16 projected vertices,
// are projected to the screen and drawn by fn_800B5528. The polygons are built in the locked cache
// (0xE0000000 and 0xE00000C0), the spans of the rows at 0xE0000180.
void atn::LayerOcclusionCPU::fn_800B47AC(const unsigned short* indices, int count, int type, int frac, const void* vertices, int clip, const Mtx* mtx) {
    atn::Vector3* polys[2];
    polys[0] = (atn::Vector3*)0xE0000000;
    polys[1] = (atn::Vector3*)0xE00000C0;
    this->m28 = (atn::LayerOcclusionCPU::Span_unk*)0xE0000180;
    SetGQR6S16_unk(frac);
    for (int i = 0; i < 16; i++) {
        lbl_807C7560[i] = 0xFFFF;
    }
    for (int t = 0; t < count / 3; t++) {
        const unsigned short i0 = indices[0];
        const unsigned short i1 = indices[1];
        const unsigned short i2 = indices[2];
        indices += 3;
        atn::Vector3 v0;
        atn::Vector3 v1;
        atn::Vector3 v2;
        atn::Vector3 pos;
        if (type == 4) {
            v0 = ((const atn::Vector3*)vertices)[i0];
            v1 = ((const atn::Vector3*)vertices)[i1];
            v2 = ((const atn::Vector3*)vertices)[i2];
        } else if (type == 1) {
            SetGQR6S16_unk(frac);
            LoadS16Vtx_unk(v0, (const short*)vertices + i0 * 3);
            LoadS16Vtx_unk(v1, (const short*)vertices + i1 * 3);
            LoadS16Vtx_unk(v2, (const short*)vertices + i2 * 3);
        }
        if (mtx != 0) {
            PSMTXMultVec(*mtx, &v0, &v0);
            PSMTXMultVec(*mtx, &v1, &v1);
            PSMTXMultVec(*mtx, &v2, &v2);
        }
        const atn::Camera& cam = atn::RenderManager::instance_->mCamera;
        if (FacingDot_unk(v0, v1, v2, cam.mPos) < 0.0f) {
            if (lbl_8087EFA8->m1E0 != 0) {
                atn::Color green(0.0f, 1.0f, 0.0f, 1.0f);
                lbl_8087EEB0->fn_80063764(v0, v1, 0.0f, green.ToU32());
                lbl_8087EEB0->fn_80063764(v1, v2, 0.0f, green.ToU32());
                lbl_8087EEB0->fn_80063764(v2, v0, 0.0f, green.ToU32());
            }
            continue;
        }
        atn::Vector3* poly = polys[0];
        poly[0] = v0;
        poly[1] = v1;
        poly[2] = v2;
        if (lbl_8087EFA8->m1E0 != 0) {
            atn::Color white(1.0f, 1.0f, 1.0f, 1.0f);
            lbl_8087EEB0->fn_80063764(v0, v1, 0.0f, white.ToU32());
            lbl_8087EEB0->fn_80063764(v1, v2, 0.0f, white.ToU32());
            lbl_8087EEB0->fn_80063764(v2, v0, 0.0f, white.ToU32());
        }
        int n = 3;
        if (clip != 0) {
            const Plane_unk* plane = cam.mFrustum.mPlanes;
            for (int i = 0; i < 6 && n >= 3; plane++, i++) {
                int out = 0;
                fn_800B4390(plane, polys[i % 2], n, polys[(i + 1) % 2], &out);
                n = out;
            }
            if (n < 3) {
                continue;
            }
            atn::Vector3* p = polys[0];
            for (int i = 0; i < n; i++) {
                pos = p[i];
                p[i] = atn::RenderManager::instance_->GetScreenPosition(pos);
            }
        } else {
            unsigned short s0 = i0 % 16;
            unsigned short s1 = i1 % 16;
            unsigned short s2 = i2 % 16;
            if (i0 == lbl_807C7560[s0]) {
                const atn::Vector3& from = lbl_807C74A0[s0];
                polys[0][0] = from;
            } else {
                polys[0][0] = atn::RenderManager::instance_->GetScreenPosition(polys[0][0]);
                lbl_807C7560[s0] = i0;
                lbl_807C74A0[s0] = polys[0][0];
            }
            if (i1 == lbl_807C7560[s1]) {
                polys[0][1] = lbl_807C74A0[s1];
            } else {
                polys[0][1] = atn::RenderManager::instance_->GetScreenPosition(polys[0][1]);
                lbl_807C7560[s1] = i1;
                lbl_807C74A0[s1] = polys[0][1];
            }
            if (i2 == lbl_807C7560[s2]) {
                polys[0][2] = lbl_807C74A0[s2];
            } else {
                polys[0][2] = atn::RenderManager::instance_->GetScreenPosition(polys[0][2]);
                lbl_807C7560[s2] = i2;
                lbl_807C74A0[s2] = polys[0][2];
            }
        }
        fn_800B5528(&polys[0][0], n);
    }
}

namespace atn {

// inferred: walks the edge (x0, y0)-(x1, y1) and stores its x on each row (left or right end of the span),
// from row y0 + skip
void LayerOcclusionCPU::fn_800B543C(int x0, int y0, int x1, int y1, int left, int skip) {
    int dx = x1 - x0;
    int dy = y1 - y0;
    if (dy == 0) {
        return;
    }
    float slope = (float)dx / (float)dy;
    int start = y0 + skip < 0 ? 0 : y0 + skip;
    int end = y1 < 32 ? y1 : 32;
    for (int y = start; y < end; y++) {
        if ((unsigned int)y <= 31) {
            int x = x0 + (int)(slope * (float)(y - y0));
            if (left) {
                this->m28[y].mLeft = x;
            } else {
                this->m28[y].mRight = x;
            }
        }
    }
}

// inferred: rows drawn by fn_800B5528 (clamp of the top and bottom rows of a polygon)
extern "C" {
// inferred: in .sdata in the original (zero data of .sdata needs explicit_zero_data, approved 2026-11-19)
#pragma push
#pragma explicit_zero_data on
int lbl_8087D888 = 0;
#pragma pop
int lbl_8087D88C = 31;
#pragma push
#pragma explicit_zero_data on
int lbl_8087D890 = 0;
#pragma pop
int lbl_8087D894 = 31;
}

// inferred: std::max
template <class T>
static inline const T& Max_unk(const T& a, const T& b) {
    return a < b ? b : a;
}

// inferred: clamps v to [lo, hi]
inline int ClampRow_unk(int v, const int& lo, const int& hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

// inferred: larger of two depths; name invented
inline float MaxDepth_unk(float a, float b) {
    float d = a - b;
    return __fsel(d, a, b);
}

// inferred: depth buffer of the layer (its local keeps it after the row offset in the register order); name invented
static inline float* Buffer_unk(LayerOcclusionCPU* layer) {
    float* buffer = layer->mBuffers[0];
    return buffer;
}

// NONMATCHING: 99.6% - `fsel f1,f1,f31,f2; fmr f31,f1` in the original, `fsel; frsp` here: __fsel returns a double. The original is
// an inline asm of one instruction that writes its first argument (0/0 with it: docs/causas10-20261225-parches); not approved
void LayerOcclusionCPU::fn_800B5528(const Vector3* verts, int count) {
    struct Point_unk {
        int x;
        int y;
    };
    int bottom;
    int maxX;
    float depth;
    int i;
    int minX;
    int top;
    int maxY;
    int minY;
    Point_unk pts[16];
    pts[0].x = (int)verts[0].x;
    pts[0].y = (int)verts[0].y;
    maxY = pts[0].y;
    minY = pts[0].y;
    maxX = pts[0].x;
    minX = pts[0].x;
    depth = verts[0].z;
    bottom = top = 0;
    for (i = 1; i < count; i++) {
        pts[i].x = (int)verts[i].x;
        pts[i].y = (int)verts[i].y;
        depth = MaxDepth_unk(depth, verts[i].z);
        minX = Min_unk(minX, pts[i].x);
        maxX = Max_unk(maxX, pts[i].x);
        if (pts[i].y < minY) {
            minY = pts[i].y;
            top = i;
        }
        if (pts[i].y > maxY) {
            maxY = pts[i].y;
            bottom = i;
        }
    }
    if (minY == maxY || minX == maxX) {
        return;
    }
    int first = top;
    while (pts[top].y == minY) {
        top = (top + count + 1) % count;
    }
    int right = (top + count - 1) % count;
    while (pts[first].y == minY) {
        first = (first + count - 1) % count;
    }
    int left = (first + count + 1) % count;
    int dir = -1;
    int flat = right != left;
    if (flat) {
        if (pts[left].x > pts[right].x) {
            int t = left;
            left = right;
            right = t;
            dir = 1;
        }
    } else {
        int next = (right + 1) % count;
        int prev = (left + count - 1) % count;
        if ((pts[next].x - pts[left].x) * (pts[prev].y - pts[left].y) -
                (pts[next].y - pts[left].y) * (pts[prev].x - pts[left].x) <
            0) {
            int t = left;
            left = right;
            right = t;
            dir = 1;
        }
    }
    int yEnd = ClampRow_unk(maxY, lbl_8087D888, lbl_8087D88C);
    int yStart = ClampRow_unk(minY, lbl_8087D890, lbl_8087D894);
    int rows = flat + (maxY - minY - 1);
    if (flat + (yEnd - yStart) - 1 <= 0) {
        return;
    }
    int skip = (flat == 0);
    do {
        int next = (left + dir + count) % count;
        fn_800B543C(pts[left].x, pts[left].y, pts[next].x, pts[next].y, 1, skip);
        skip = 0;
        left = next;
    } while (left != bottom);
    skip = (flat == 0);
    int back = -dir;
    do {
        int next = (right + back + count) % count;
        fn_800B543C(pts[right].x - 1, pts[right].y, pts[next].x - 1, pts[next].y, 0, skip);
        skip = 0;
        right = next;
    } while (right != bottom);
    float* buffer = Buffer_unk(this);
    int y0 = minY + 1 - flat;
    for (int y = y0; y < y0 + rows; y++) {
        if ((unsigned int)y <= 31) {
            LayerOcclusionCPU::Span_unk* span = &this->m28[y];
            float* row = &buffer[y * 32];
            float* p = &row[span->mLeft];
            for (int x = span->mLeft; x <= span->mRight && x < 32; p++, x++) {
                if (x >= 0 && *p > depth) {
                    *p = depth;
                }
            }
        }
    }
}

// inferred: limits of the screen box and of the cells tested by fn_800B6218
// inferred: limits used by the code at 0x800B5994 (not written)
// inferred: the original keeps the zeros in .sdata, which MWCC only does with explicit_zero_data (approved
// exception, only around the zero definitions; without it they go to .sbss)
extern "C" {
#pragma push
#pragma explicit_zero_data on
float lbl_8087D898 = 0.0f;
float lbl_8087D89C = 0.0f;
float lbl_8087D8A0 = 0.0f;
float lbl_8087D8A4 = 0.0f;
int lbl_8087D8A8 = 0;
#pragma pop
int lbl_8087D8AC = 31;
#pragma push
#pragma explicit_zero_data on
int lbl_8087D8B0 = 0;
#pragma pop
int lbl_8087D8B4 = 31;
#pragma push
#pragma explicit_zero_data on
int lbl_8087D8B8 = 0;
#pragma pop
int lbl_8087D8BC = 31;
#pragma push
#pragma explicit_zero_data on
int lbl_8087D8C0 = 0;
#pragma pop
int lbl_8087D8C4 = 31;
}

extern "C" void PSMTXMultVecArray(const Mtx m, const atn::Vector3* src, atn::Vector3* dst, unsigned long count);
extern "C" double floor(double x);
extern "C" double ceil(double x);

// inferred: clamps v to [lo, hi]
inline float ClampF_unk(float v, const float& lo, const float& hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

// inferred: bounds of the 8 corners of the box transformed by m (same as the inline ProjectBox_unk of
// atn/Geometry_unk.cpp with a 3x4 matrix); name invented
inline AABB_unk ViewBox_unk(const Mtx m, const AABB_unk* box) {
    // inferred: max z and y read first (they decide which values get saved FPRs)
    float maxZ = box->mMax.z;
    float maxY = box->mMax.y;
    Vector3 corners[8];
    corners[0] = Vector3(box->mMax.x, maxY, maxZ);
    corners[1] = Vector3(box->mMin.x, maxY, maxZ);
    corners[2] = Vector3(box->mMax.x, box->mMin.y, maxZ);
    corners[3] = Vector3(box->mMin.x, box->mMin.y, maxZ);
    corners[4] = Vector3(box->mMax.x, maxY, box->mMin.z);
    corners[5] = Vector3(box->mMin.x, maxY, box->mMin.z);
    corners[6] = Vector3(box->mMax.x, box->mMin.y, box->mMin.z);
    corners[7] = Vector3(box->mMin.x, box->mMin.y, box->mMin.z);
    PSMTXMultVecArray(m, corners, corners, 8);
    Vector3 max(corners[0]);
    Vector3 min(corners[0]);
    __VecMinMax(&min.x, &max.x, &corners[1].x, &min.x, &max.x);
    __VecMinMax(&min.x, &max.x, &corners[2].x, &min.x, &max.x);
    __VecMinMax(&min.x, &max.x, &corners[3].x, &min.x, &max.x);
    __VecMinMax(&min.x, &max.x, &corners[4].x, &min.x, &max.x);
    __VecMinMax(&min.x, &max.x, &corners[5].x, &min.x, &max.x);
    __VecMinMax(&min.x, &max.x, &corners[6].x, &min.x, &max.x);
    __VecMinMax(&min.x, &max.x, &corners[7].x, &min.x, &max.x);
    return AABB_unk(min, max);
}

// inferred: the box (world coordinates) is hidden by the occlusion buffer: bounds of its corners in view
// space, outside the near/far range -> visible; screen rectangle, too small -> hidden, too large ->
// visible, else tested against the buffer pyramid from its smallest level (fn_800B64DC)
int atn::LayerOcclusionCPU::fn_800B5994(const atn::AABB_unk* box) {
    if (this->m2C == 0) {
        return 0;
    }
    atn::AABB_unk view = ViewBox_unk(atn::RenderManager::instance_->mCamera.mView.m, box);
    atn::RenderManager* rm = atn::RenderManager::instance_;
    if (view.mMin.z < -rm->mCamera.mFar || view.mMax.z > -rm->mCamera.mNear) {
        if (lbl_8087EFA8->m1DC != 0) {
            box->fn_8006FE08(0xFFFFFFFF);
        }
        return 0;
    }
    atn::AABB_unk screen;
    screen.fn_800704DC(&view);
    float width = lbl_8087EEE0->mWidth;
    float height = lbl_8087EEE0->mHeight;
    screen.mMin.x = atn::ClampF_unk(screen.mMin.x, lbl_8087D898, width);
    screen.mMin.y = atn::ClampF_unk(screen.mMin.y, lbl_8087D89C, height);
    screen.mMax.x = atn::ClampF_unk(screen.mMax.x, lbl_8087D8A0, width);
    screen.mMax.y = atn::ClampF_unk(screen.mMax.y, lbl_8087D8A4, height);
    float w = screen.mMax.x - screen.mMin.x;
    float h = screen.mMax.y - screen.mMin.y;
    float area = w * h;
    if (w < lbl_8087EFA8->m1F4 && h < lbl_8087EFA8->m1F4 && area < lbl_8087EFA8->m1F4) {
        if (lbl_8087EFA8->m1DC != 0) {
            lbl_8087EEB0->fn_800610A4(0xFFFFFF00, screen.mMin.x, screen.mMin.y, 0.0f, w, h);
        }
        return 1;
    }
    float scaleX = 32.0f / lbl_8087EEE0->mWidth;
    float scaleY = 32.0f / lbl_8087EEE0->mHeight;
    int x0 = atn::ClampRow_unk((int)(float)floor(screen.mMin.x * scaleX), lbl_8087D8A8, lbl_8087D8AC);
    int y0 = atn::ClampRow_unk((int)(float)floor(screen.mMin.y * scaleY), lbl_8087D8B0, lbl_8087D8B4);
    int x1 = atn::ClampRow_unk((int)(float)ceil(screen.mMax.x * scaleX), lbl_8087D8B8, lbl_8087D8BC);
    int y1 = atn::ClampRow_unk((int)(float)ceil(screen.mMax.y * scaleY), lbl_8087D8C0, lbl_8087D8C4);
    if (x1 - x0 >= 31 || y1 - y0 >= 31) {
        if (lbl_8087EFA8->m1E4 != 0) {
            box->fn_8006FE08(0xFF0000FF);
        }
        return 0;
    }
    if (fn_800B64DC(x0, y0, x1, y1, screen.mMin.z, 4) != 0) {
        if (lbl_8087EFA8->m1DC != 0) {
            lbl_8087EEB0->fn_800610A4(0xFFFF0000, screen.mMin.x, screen.mMin.y, 0.0f, w, h);
        }
        if (lbl_8087EFA8->m1E4 != 0) {
            box->fn_8006FE08(0xFF00FFFF);
        }
        return 1;
    }
    if (lbl_8087EFA8->m1DC != 0) {
        lbl_8087EEB0->fn_800610A4(0xFF7F7F7F, screen.mMin.x, screen.mMin.y, 0.0f, w, h);
    }
    if (lbl_8087EFA8->m1E4 != 0) {
        box->fn_8006FE08(0xFF00FF00);
    }
    return 0;
}

// inferred: zeros kept in .sdata as above (explicit_zero_data, approved exception)
extern "C" {
#pragma push
#pragma explicit_zero_data on
float lbl_8087D8C8 = 0.0f;
float lbl_8087D8CC = 0.0f;
float lbl_8087D8D0 = 0.0f;
float lbl_8087D8D4 = 0.0f;
int lbl_8087D8D8 = 0;
#pragma pop
int lbl_8087D8DC = 31;
#pragma push
#pragma explicit_zero_data on
int lbl_8087D8E0 = 0;
#pragma pop
int lbl_8087D8E4 = 31;
#pragma push
#pragma explicit_zero_data on
int lbl_8087D8E8 = 0;
#pragma pop
int lbl_8087D8EC = 31;
#pragma push
#pragma explicit_zero_data on
int lbl_8087D8F0 = 0;
#pragma pop
int lbl_8087D8F4 = 31;
}

float fn_800B65B4(LayerOcclusionCPU* layer, int x0, int y0, int x1, int y1, float depth);

// inferred: part of the box (world coordinates) that is hidden: projects it, takes the cells of the 32x32
// buffer it covers and tests them at its nearest depth
float LayerOcclusionCPU::fn_800B6218(const AABB_unk* box) {
    AABB_unk screen;
    screen.fn_8006FEBC(box);
    float width = lbl_8087EEE0->mWidth;
    float height = lbl_8087EEE0->mHeight;
    screen.mMin.x = ClampF_unk(screen.mMin.x, lbl_8087D8C8, width);
    screen.mMin.y = ClampF_unk(screen.mMin.y, lbl_8087D8CC, height);
    screen.mMax.x = ClampF_unk(screen.mMax.x, lbl_8087D8D0, width);
    screen.mMax.y = ClampF_unk(screen.mMax.y, lbl_8087D8D4, height);
    float scaleX = 32.0f / lbl_8087EEE0->mWidth;
    float scaleY = 32.0f / lbl_8087EEE0->mHeight;
    int x0 = ClampRow_unk((int)(float)floor(screen.mMin.x * scaleX), lbl_8087D8D8, lbl_8087D8DC);
    int y0 = ClampRow_unk((int)(float)floor(screen.mMin.y * scaleY), lbl_8087D8E0, lbl_8087D8E4);
    int x1 = ClampRow_unk((int)(float)ceil(screen.mMax.x * scaleX), lbl_8087D8E8, lbl_8087D8EC);
    int y1 = ClampRow_unk((int)(float)ceil(screen.mMax.y * scaleY), lbl_8087D8F0, lbl_8087D8F4);
    return fn_800B65B4(this, x0, y0, x1, y1, screen.mMin.z);
}

// inferred: the rectangle (x0, y0)-(x1, y1) of the buffer, at `depth`, is hidden at the level `level` of
// the buffer pyramid (each visible cell is tested again one level lower)
int LayerOcclusionCPU::fn_800B64DC(int x0, int y0, int x1, int y1, float depth, int level) {
    int sx0 = x0 >> level;
    int sy0 = y0 >> level;
    int sx1 = x1 >> level;
    int sy1 = y1 >> level;
    float* data = this->mBuffers[level];
    int width = 32 >> level;
    float bias = lbl_8087EFA8->m1D8;
    for (int y = sy0; y <= sy1; y++) {
        for (int x = sx0; x <= sx1; x++) {
            // inferred: the bias added to a copy of the cell (operand order and destination of the fadds)
            float v = data[y * width + x];
            v += bias;
            if (depth <= v) {
                return 0;
            }
            if (level > 0) {
                return fn_800B64DC(x0, y0, x1, y1, depth, level - 1);
            }
        }
    }
    return 1;
}

// inferred: part of the rectangle (x0, y0)-(x1, y1) of the full buffer that is behind `depth`
__declspec(noinline) float fn_800B65B4(LayerOcclusionCPU* layer, int x0, int y0, int x1, int y1, float depth) {
    float* data = layer->mBuffers[0];
    int count = 0;
    float bias = lbl_8087EFA8->m1D8;
    for (int y = y0; y <= y1; y++) {
        for (int x = x0; x <= x1; x++) {
            float v = data[y * 32 + x];
            v += bias;
            if (depth > v) {
                count++;
            }
        }
    }
    return (float)count / (float)((x1 - x0 + 1) * (y1 - y0 + 1));
}

} // namespace atn
