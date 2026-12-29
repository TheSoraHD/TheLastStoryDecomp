#ifndef GAME_FIELDHELPERS_UNK_H
#define GAME_FIELDHELPERS_UNK_H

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

#endif
