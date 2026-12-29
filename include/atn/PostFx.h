#ifndef ATN_POSTFX_H
#define ATN_POSTFX_H

#include "atn/GXDecl.h"
#include "atn/GraphicsDevice.h"
#include "atn/RenderManager.h"
#include "atn/PostFxManager.h"
#include "atn/IRender.h"
#include "atn/IPostFx.h"

// inferred: the graphics device (lbl_8087EEE0, atn/GraphicsDevice.h): size of the frame, texture binds and the
// viewport of the passes
extern "C" atn::GraphicsDevice_unk* lbl_8087EEE0;

namespace atn {



} // namespace atn

// inferred: directional blur pass (atn/PostFxBloom.cpp): draws `src` five times with offsets of (dx, dy) and
// copies the result to `dst`
extern "C" void fn_800A981C(GXTexObj* src, void* dst, int width, int height, int format, const float* weights,
                            int forward, float dx, float dy);

// inferred: GX color of a color (name invented)
static inline GXColor ToGXColor_unk(const atn::Color& c) {
    GXColor r;
    r.r = 255.0f * c.r;
    r.g = 255.0f * c.g;
    r.b = 255.0f * c.b;
    r.a = 255.0f * c.a;
    return r;
}

#endif
