#ifndef ATN_POSTFXBLOOM_H
#define ATN_POSTFXBLOOM_H

#include "atn/IPostFx.h"
#include "atn/GXDecl.h"

namespace atn {

class PostFxBloom : public IPostFx {
public:
    PostFxBloom();
    virtual ~PostFxBloom() {}
    virtual void vf10(RenderManager* view);

    GXTexObj m04;
    GXTexObj m24;
};

} // namespace atn

#endif
