#ifndef ATN_POSTFXDOF_H
#define ATN_POSTFXDOF_H

#include "atn/IPostFx.h"
#include "atn/GXDecl.h"

namespace atn {

class PostFxDof : public IPostFx {
public:
    PostFxDof();
    virtual ~PostFxDof() {}
    virtual void vf10(RenderManager* view);
    void fn_800ACCB8();

    int m04;        // 0x04: inferred: last mE0
    GXTexObj m08;   // 0x08
    GXTexObj m28;   // 0x28
    GXTexObj m48;   // 0x48: inferred: depth lookup table (256x256 IA8)
    void* mTable;   // 0x68
    int m6C;        // 0x6C: inferred: table built for these depths
    int m70;
    int m74;
    int m78;
};

} // namespace atn

#endif
