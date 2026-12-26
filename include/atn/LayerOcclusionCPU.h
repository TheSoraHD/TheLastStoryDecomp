#ifndef ATN_LAYEROCCLUSIONCPU_H
#define ATN_LAYEROCCLUSIONCPU_H

#include "atn/Layer3D.h"

namespace atn {

struct OccTree_unk;     // atn/LayerOcclusionCPU.cpp
struct OccModel_unk;
struct OccMeshList_unk;

// inferred: software occlusion buffer (32x32 depth with 4 smaller levels; atn/LayerOcclusionCPU.cpp,
// created by atn/RenderSystem_unk.cpp)
class LayerOcclusionCPU : public IRenderLayer {
public:
    void fn_800B543C(int, int, int, int, int, int);
    void fn_800B5528(const Vector3*, int);
    float fn_800B6218(const AABB_unk*);
    int fn_800B64DC(int, int, int, int, float, int);
    void fn_800B47AC(const unsigned short*, int, int, int, const void*, int, const Mtx*);
    int fn_800B5994(const atn::AABB_unk*);
    LayerOcclusionCPU();
    virtual ~LayerOcclusionCPU();
    virtual void vf10(void* arg);
    virtual void vf14(void* arg);
    virtual void vf1C();
    virtual void vf20();

    void fn_800B448C(const OccTree_unk* tree, void* frustum, int index);
    void fn_800B4694(OccModel_unk* model, OccMeshList_unk* list);

    float* mBuffers[5]; // 0x14: inferred: (32 >> i) squared values each
    struct Span_unk {
        int mLeft;
        int mRight;
    }* m28;             // inferred: x range of each row of the triangle being drawn (fn_800B543C)
    int m2C;            // inferred: something was drawn this frame
};

} // namespace atn

#endif
