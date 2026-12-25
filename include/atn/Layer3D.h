#ifndef ATN_LAYER3D_H
#define ATN_LAYER3D_H

#include "atn/Mindows_unk.h"

// inferred: registers a debug toggle `name` bound to `flag` (AddBool of atn/MindowsCommon.h: callback
// called with `arg` and the address of the value pointer)

namespace atn {

// inferred: node of the list of render objects passed to IRenderLayer::vf14 (names invented)
struct RenderObj_unk {
    virtual ~RenderObj_unk(); // inferred: 0x08: the real object (atn/IRender.h) starts with its virtual destructor
    virtual int vf0C();           // inferred: nonzero when hidden (atn/LayerOcclusionCPU.cpp)
    virtual void vf10(void* arg); // draw
    virtual void vf14();
    virtual void vf18(void* arg); // pre-render
};
struct RenderNode_unk {
    RenderObj_unk* mObj;   // 0x00
    float m04;             // 0x04: inferred: sort depth
    RenderNode_unk* mNext; // 0x08
};

// inferred: render layer interface. Field meaning unknown; values are those set by the
// inlined constructors (see LayerPost3D::LayerPost3D at 0x800B66A4).
class IRenderLayer {
public:
    void fn_804ABF00(int flags) { m0C = flags; } // inferred: weak copy 0x804ABF00
    int fn_804ABEF8() { return m0C; } // inferred: weak copy 0x804ABEF8
    IRenderLayer(const char* name, int arg0C = -1, int arg10 = -1) : m04(1), mName(name), m0C(arg0C), m10(arg10) {}
    virtual ~IRenderLayer() {}
    virtual void vf0C(atn::MindowsFolder* menu) { menu->fn_80087994(mName, &m04, 0, 0); } // 0x800B320C (weak)
    virtual void vf10(void*) = 0; // inferred: queues the draw list (LayerShadow and LayerOcclusionCPU read it)
    virtual void vf14(void*) = 0;
    virtual void vf18(void*) {} // 0x800B3208 (weak); inferred: gets the draw list as vf14 (fn_800BDBC8 passes it)
    virtual void vf1C() = 0;
    virtual void vf20() = 0;

    int m04;
    const char* mName; // 0x08
    int m0C;
    int m10;
};

// inferred from the vtable __vt__Q23atn7Layer3D
class Layer3D : public IRenderLayer {
public:
    Layer3D(const char* name, int arg0C = -1, int arg10 = -1) : IRenderLayer(name, arg0C, arg10), m14(1), m18(0) {}
    Layer3D(const char*, int, int, int); // inferred: last: m14 (body in atn/RenderSystem_unk.cpp)
    virtual ~Layer3D() {}
    virtual void vf10(void*) {} // 0x800B3870 (weak)
    virtual void vf14(void* arg);
    virtual void vf18(void*);
    virtual void vf1C();
    virtual void vf20();

    int m14;
    unsigned int m18;            // inferred: number of deferred nodes in m1C
    RenderNode_unk* m1C[16];     // inferred: deferred nodes (drawn by vf18)
};

// inferred from the vtable __vt__Q23atn7Layer2D (0x80779048)
class Layer2D : public IRenderLayer {
public:
    Layer2D(const char* name, int arg0C = -1, int arg10 = -1) : IRenderLayer(name, arg0C, arg10) {}
    virtual ~Layer2D() {}
    virtual void vf10(void*) {} // 0x800B3228 (weak)
    virtual void vf14(void* arg); // 0x800B3464
    virtual void vf1C();          // 0x800B34C0
    virtual void vf20();          // 0x800B35F4
};

// inferred from the vtable __vt__Q23atn14LayerPrerender (0x80779010); the inline constructor is
// the one built by RenderSystem (fn_800BC874)
class LayerPrerender : public IRenderLayer {
public:
    LayerPrerender() : IRenderLayer("Prerender") {}
    virtual void vf10(void*) {}
    virtual void vf14(void* arg);
    virtual void vf1C();
    virtual void vf20();
};

// inferred from the vtable __vt__Q23atn13LayerZPrePass (0x80778FD0)
class LayerZPrePass : public Layer3D {
public:
    LayerZPrePass() : Layer3D("ZPrePass") {}
    virtual void vf1C();
    virtual void vf20();
};

// inferred from the vtable __vt__Q23atn9Layer2D3D (0x80778F90)
class Layer2D3D : public Layer3D {
public:
    Layer2D3D() : Layer3D("2D 3D Object", -1, -1, 0) {}
    virtual void vf1C();
};

} // namespace atn

#endif
