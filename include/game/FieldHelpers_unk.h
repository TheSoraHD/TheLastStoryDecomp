#ifndef GAME_FIELDHELPERS_UNK_H
#define GAME_FIELDHELPERS_UNK_H

#include "atn/ColliManager_unk.h"
#include "game/BattleTask.h"
#include "game/GameCamera.h"
#include "game/GameScene.h"
#include "game/GameTask.h"

// Steps on the field (lbl_8087F430) that the units of the enemies repeat; names invented. Static, so that the units
// that do not use one of them emit nothing.

// inferred: route table of the field
static inline GameScene* TableOf_unk(GameTask* task) {
    return task->m10D8;
}

// inferred: place `id` of the route table (0 if it has none)
static inline gs::WarpPoint* FindRoutePlace2_unk(GameScene* table, int id) {
    for (unsigned int i = 0; i < table->m78.size(); i++) {
        gs::WarpPoint* places = table->m78.mData;
        if (id == places[i].mId) {
            return &places[i];
        }
    }
    return 0;
}
static inline gs::WarpPoint* FindRoutePlace3_unk(int id) {
    GameScene* table = lbl_8087F430->m10D8;
    for (unsigned int i = 0; i < table->m78.size(); i++) {
        gs::WarpPoint* places = table->m78.mData;
        if (id == places[i].mId) {
            return &places[i];
        }
    }
    return 0;
}

// inferred: shakes the camera
static inline void ShakeCamera_unk(GameTask* field, int frames, float width, float height) {
    field->mCamera.mShake.mFrame = field->mCamera.mShake.mFrame % 2;
    field->mCamera.mShake.mLength = frames;
    field->mCamera.mShake.mWidth = width;
    field->mCamera.mShake.mHeight = height;
}

// inferred: the camera looks at `pos` (GameCamera::fn_8026610C with the target as a parameter)
static inline void SetCamTarget_unk(GameCameraTarget_unk& target, const atn::Vector3& pos, float fovy, int keep) {
    target.m01 = target.m00;
    target.m00 = 1;
    target.mPos = pos;
    target.m24 = fovy;
    target.m04 = keep != 0 ? target.m08 : 0;
}

// inferred: route table of the current field
static inline GameScene* Scene_unk() {
    return lbl_8087F430->m10D8;
}

// inferred: camera of the field
static inline const atn::Camera& GameCam_unk(const GameTask* task) {
    return task->mCamera.mCamera;
}

// codegen: target of the camera (named local: registers)
static inline GameCameraTarget_unk* CamTargetOf_unk(GameTask* g) {
    GameCameraTarget_unk* t = &g->mCamera.mTarget;
    return t;
}

// codegen: SetCamTarget_unk through a pointer by reference
static inline void SetCamTarget_unk(GameCameraTarget_unk* const& t, const atn::Vector3& pos, float f, int keep) {
    t->m01 = t->m00;
    t->m00 = 1;
    t->mPos = pos;
    t->m24 = f;
    t->m04 = keep != 0 ? t->m08 : 0;
}

// inferred: sets the event flag `flag` of the field unless it is already set
static inline void SetFlagOnce_unk(int flag) {
    if (lbl_8087F430->fn_80370A78(flag) == 0) {
        lbl_8087F430->fn_80370AE4(flag, 1);
    }
}

// inferred: the camera leaves the character that it follows; ResetCamera_unk leaves its mode too
static inline void ReleaseCamera_unk(GameTask* field) {
    field->mCamera.m834 = 0;
    field->mCamera.mTarget.m00 = 0;
}
static inline void ResetCamera_unk(GameTask* field) {
    field->mCamera.m834 = 0;
    field->mCamera.m46C.mMode = 0;
    field->mCamera.mTarget.m00 = 0;
}

// inferred: the collision world and the battle manager through a getter, as the weak copies 0x801404F8 and 0x8013A194
static inline ColliManager_unk* World_unk() {
    return lbl_8087EE98;
}
static inline BattleTask* Battle_unk() {
    return lbl_8087F048;
}

#endif
