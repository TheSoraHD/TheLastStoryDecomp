#ifndef ATN_LAYERPOSTFX_H
#define ATN_LAYERPOSTFX_H

#include "atn/Layer3D.h"
#include "math/Vec.h"
#include "atn/Vec2_unk.h"

namespace atn {


class LayerPostFx : public IRenderLayer {
public:
    LayerPostFx();
    virtual ~LayerPostFx();
    virtual void vf10(void*);
    virtual void vf14(void* arg);
    virtual void vf1C();
    virtual void vf20();

    Vec2_unk mSaved; // 0x14: GraphicsDevice_unk::mOffset saved in vf1C, restored in vf20
};

} // namespace atn

#endif
