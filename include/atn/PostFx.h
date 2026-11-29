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
extern "C" void fn_80075F58(atn::GraphicsDevice_unk* device, int x, int y, int w, int h); // inferred: viewport
extern "C" void fn_80075DEC(atn::GraphicsDevice_unk* device);  // inferred: restores the viewport

namespace atn {



} // namespace atn


#endif
