#include "atn/GraphicsDevice.h"
#include "atn/RenderSetting_unk.h"
#include "atn/LayerReflect.h"
#include "atn/DrawHelper.h"
#include "atn/Helpers_unk.h"


namespace atn {

LayerReflect::LayerReflect() : Layer3D("Reflect", 3, -27) {
    mTexture.fn_800D5B58(lbl_8087EEE0->mWidth / 2, lbl_8087EEE0->mHeight / 2, 4, 0, "ReflectionTexture");
    GXInitTexObjLOD(&mTexture.mObj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
}

void LayerReflect::vf1C() {
    atn::GraphicsDevice_unk* mgr = lbl_8087EEE0;
    Layer3D::vf1C();
    int h = GXGetTexObjHeight(&mTexture.mObj);
    int w = GXGetTexObjWidth(&mTexture.mObj);
    mgr->fn_80075F58(0, 0, w, h);
}

void LayerReflect::vf20() {
    atn::GraphicsDevice_unk* mgr = lbl_8087EEE0;
    int w = GXGetTexObjWidth(&mTexture.mObj);
    int h = GXGetTexObjHeight(&mTexture.mObj);
    unsigned int argb = mgr->mClearColor;
    void* image = mTexture.mImage;
    GXSetCopyClear(ToGXColor_unk(argb), 0xFFFFFF);
    GXSetZMode(1, 3, 1);
    GXSetTexCopySrc(0, 0, w, h);
    GXSetTexCopyDst(w, h, 4, 0);
    GXCopyTex(image, 1);
    GXPixModeSync();
    Layer3D::vf20();
    lbl_8087EEE0->fn_80075DEC();
    if (lbl_8087EFA8->m308 != 0) {
        atn::GraphicsDevice_unk* m = lbl_8087EEE0;
        int height = m->mHeight;
        lbl_8087EEB0->fn_8005DFC8(-1, &mTexture, 0, 32.0f, (float)(height - height / 4) - 16.0f, 0.0f,
                                  (float)m->mWidth / 4.0f, (float)height / 4.0f);
    }
}

} // namespace atn
