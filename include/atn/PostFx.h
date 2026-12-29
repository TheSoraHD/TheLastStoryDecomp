#ifndef ATN_POSTFX_H
#define ATN_POSTFX_H

#include "atn/GXDecl.h"
#include "atn/GraphicsDevice.h"
#include "atn/RenderManager.h"
#include "atn/PostFxManager.h"
#include "atn/IRender.h"
#include "atn/IPostFx.h"
#include "atn/Helpers_unk.h"

// inferred: directional blur pass (atn/PostFxBloom.cpp): draws `src` five times with offsets of (dx, dy) and
// copies the result to `dst`
extern "C" void fn_800A981C(GXTexObj* src, void* dst, int width, int height, int format, const float* weights,
                            int forward, float dx, float dy);

#endif
