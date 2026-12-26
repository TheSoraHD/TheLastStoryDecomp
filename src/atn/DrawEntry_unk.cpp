// atn/DrawEntry_unk.cpp: draw state of a model (constructor, used by atn::ModelBase::fn_8008E818) and the walk over its nodes
// (file name invented).
//
// inferred: a file of its own, after atn/ModelDraw_unk.cpp: its 15.0f starts at 0x80880C70, aligned to 8 behind four bytes of
// padding (0x80880C6C), as the .sdata2 of every file; neither function uses the statics of ModelDraw_unk.
#include "atn/RenderSetting_unk.h"
#include "atn/Camera_unk.h"
#include "atn/GraphicsDevice.h"
#include "atn/GXDecl.h"
#include "atn/LH_Model.h"
#include "atn/Material_unk.h"
#include "atn/LayerShadow.h"
#include "atn/Shader_unk.h"
#include "atn/Sphere.h"
#include "atn/Texture_unk.h"
#include "game/GimmickCommon.h"
#include "math/Vec.h"
#include "std/new.h"
#include "atn/DrawHelper.h"
#include "atn/Scene.h"
#include "atn/RenderManager.h"
#include "atn/Layer3D.h"
#include "atn/ColorMatrixParam_unk.h"
#include "atn/ModelVtx_unk.h"
#include "atn/Array_unk.h"
#include "atn/FixedArray.h"
#include "macros.h"

#include "atn/LightSetFree_unk.h"
#include "atn/DrawModel_unk.h"
#include "atn/DrawEntry_unk.h"

extern "C" atn::RenderConfig* lbl_8087EFA8; // inferred: render options

extern "C" {
void fn_8009D58C(DrawEntry_unk* entry, DrawNode_unk* node, DrawPart_unk* part, int visible);
void fn_8009E448(DrawEntry_unk* entry, DrawNode_unk* root);
}

// inferred: the column lengths through ColLen_unk (z first, as MaxScale_unk of gmk/ArenaFloor.cpp) and the callbacks
// copied member by member (one word at a time in the original)
// inferred: length of a column of a matrix (name invented, as in gmk/ArenaFloor.cpp)
static inline float ColLen_unk(const Mtx m, int i) {
    return atn::Vector3(m[0][i], m[1][i], m[2][i]).Length_unk();
}

DrawEntry_unk::DrawEntry_unk(atn::LH_Model* model, Mtx* mtx, Mtx* nodes, int m18, DrawColor_unk* color,
                             DrawMaterials_unk* mats, DrawRemap_unk* remap, const atn::Sphere* sphere, int* m40,
                             unsigned int flags, atn::Scene* lens, int m98, const DrawCallback_unk* cb)
    : m00(-1), m04(flags), m08(model), m10(mtx), m14(nodes), m18(m18), m1C(color), m20(mats), m24(remap), m28(0),
      m30(*sphere), m40(m40), m44(0), m48(0), m4C(0), m50(0), m54(0), m58(0), m5C(0),
      m60(), m84(lens) {
    m88.mFunc1 = cb->mFunc1;
    m88.mFunc2 = cb->mFunc2;
    m88.mArg1 = cb->mArg1;
    m88.mArg2 = cb->mArg2;
    this->m98 = m98;
    m0C = (DrawModel_unk*)m08->fn_80475DF8();
    Mtx& m = *m10;
    float sz = ColLen_unk(m, 2);
    float sy = ColLen_unk(m, 1);
    float sx = ColLen_unk(m, 0);
    atn::Vector3 scale(sx, sy, sz);
    // inferred: MAX macro (the inner maximum is evaluated twice in the original)
    m2C = MAX(scale.x, MAX(scale.y, scale.z));
    if (m30.mRadius < 15.0f || (m04 & 4) == 4) {
        m28 = 1;
    }
    m60 = LightSet_unk::fn_8007A36C(lbl_8087EEF8, atn::Vector3(m30.mCenter), m30.mRadius, (int)m84);
}

void fn_8009E448(DrawEntry_unk* entry, DrawNode_unk* root) {
    int visible = 1;
    if ((((entry->m04 & 8) == 8 && lbl_8087EFA8->m104.mEnabled != 0) || lbl_8087EFA8->m13C != 0) &&
        lbl_8087EFA8->m150 != 0) {
        if ((&atn::RenderManager::instance_->mShadowCamera.mFrustum)->fn_8004FF58(&entry->m30) == 0) {
            visible = 0;
        }
    }
    for (unsigned int i = 0; i < entry->m54; i++) {
        DrawNode_unk* node = entry->m0C->m48[entry->m50[i]];
        int index = entry->m40 != 0 ? entry->m40[node->m18] : node->m18;
        if (entry->m44[index] == 0) {
            continue;
        }
        if (entry->m48 != 0 && !(node->m10[0] == 'o' && node->m10[1] == 'p' && node->m10[2] == '_')) {
            continue;
        }
        for (int j = 0; j < node->m70; j++) {
            fn_8009D58C(entry, node, &node->m74[j], visible);
        }
    }
}
