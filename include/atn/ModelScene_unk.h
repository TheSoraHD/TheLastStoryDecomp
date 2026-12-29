#ifndef ATN_MODELSCENE_UNK_H
#define ATN_MODELSCENE_UNK_H

#include "atn/Model_unk.h"
#include "atn/RenderManager.h"
#include "atn/Scene.h"

// inferred: flag tests of the model flags and the scene of a model (the current one by default) as inline expressions,
// for atn/Model.cpp and atn/ModelInstance.cpp (names invented)
namespace atn {

static inline int TestFlags_unk(unsigned int flags, unsigned int flag) {
    return (flags & flag) == flag;
}

static inline int IsMirrored_unk(unsigned int flags) {
    return TestFlags_unk(flags, 0x400) || TestFlags_unk(flags, 0x800);
}

static inline Scene* CurrentScene_unk() {
    return RenderManager::instance_->mScene;
}

static inline Scene* SceneOr_unk(Scene* scene) {
    return scene == 0 ? CurrentScene_unk() : scene;
}

static inline int SceneReflects_unk(ModelBase* model) {
    return SceneOr_unk(model->m1DC)->mReflectChara != 0 || (model->mFlags & 0x1000) == 0x1000;
}

// inferred: the model is drawn in the reflection pass (flags 0x400 or 0x800, and the scene reflects the
// characters or flag 0x1000)
static inline int IsReflected_unk(ModelBase* model) {
    return IsMirrored_unk(model->mFlags) && SceneReflects_unk(model);
}

} // namespace atn

#endif
