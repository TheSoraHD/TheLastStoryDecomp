#ifndef ATN_POSTFXDAMAGE_H
#define ATN_POSTFXDAMAGE_H

#include "atn/IPostFx.h"

namespace atn {

class PostFxDamage : public IPostFx {
public:
    PostFxDamage();
    virtual ~PostFxDamage() {}
    virtual void vf10(RenderManager* view);
};

} // namespace atn

#endif
