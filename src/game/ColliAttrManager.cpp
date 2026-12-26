#include "db/MapIdTable_unk.h"
#include "atn/EffectManager.h"
#include "atn/ColliManager_unk.h"
#include "game/ColliAttrManager.h"
#include "atn/SoundManager.h"
#include "atn/Memory.h"
#include "atn/SoundRef.h"
#include "game/CharaTask.h"
#include "atn/RenderManager.h"
#include "atn/Scene.h"
#include "math/VecAssign_unk.h"
#include "atn/ColliBase.h"

extern "C" int sprintf(char* buf, const char* fmt, ...);
extern "C" int strcmp(const char* a, const char* b);
extern "C" int rand();

#include "db/ColliAttrTable_unk.h"

struct ColliManager_unk;
extern "C" ColliManager_unk* lbl_8087EE98;

namespace atn {
struct Camera;
}

// inferred: translation of a node matrix (name invented)
static inline atn::Vector3 NodePos_unk(MtxPtr mtx) {
    return atn::Vector3(mtx[0][3], mtx[1][3], mtx[2][3]);
}

inline atn::Scene* CharaTask::GetLens_unk() {
    return (mMotion.m1DC == 0) ? atn::RenderManager::instance_->mScene : mMotion.m1DC;
}

#include "math/Color4f_unk.h"
// inferred: effect color (Color4f_unk) built from an ARGB word (as in game/CharaTask.cpp)
struct ColorF_unk : public Color4f_unk {
    ColorF_unk(unsigned int argb) {
        r = (1.0f / 255.0f) * (float)((argb >> 16) & 0xFF);
        g = (1.0f / 255.0f) * (float)((argb >> 8) & 0xFF);
        b = (1.0f / 255.0f) * (float)(argb & 0xFF);
        a = (1.0f / 255.0f) * (float)(argb >> 24);
    }
};
namespace atn {
class EffectManager;
}
extern "C" atn::EffectManager* lbl_8087F3C0;
extern "C" void fn_80232B7C(const void* owner, int group);
extern "C" atn::SoundRef fn_800C344C(const char* name, const void* pos, int arg2, int arg3, float volume);

// inferred: converts a [0,1] float channel to 0..255 (as in game/ChaserNpc.cpp)
static inline unsigned int ToU8_unk(float f) {
    return (f >= 1.0f) ? 255 : (f <= 0.0f) ? 0 : (unsigned int)(f * 255.0f + 0.5f);
}

// inferred: suffixes of the sound names (none, left, right)
static const char* const sSideSuffix[] = {"", "_L", "_R", 0};

ColliAttrManager* ColliAttrManager::sInstance;

ColliAttrManager* ColliAttrManager::fn_801839FC(atn::Task* parent) {
    if (parent != 0 && sInstance == 0) {
        sInstance = new ((MemoryTag)12, "", "", 0) ColliAttrManager(parent);
    }
    return sInstance;
}

ColliAttrManager::~ColliAttrManager() {
    sInstance = 0;
    Release_unk();
    mEfp.Destroy();
}

int ColliAttrManager::vf0C() {
    return fn_800D3FA4();
}

void ColliAttrManager::vf10() {
    if (mLoading) {
        int loading = 0;
        for (unsigned int i = 0; i < mEntries.mSize; i++) {
            if (mEntries.mData[i].mRes->IsLoading()) {
                loading = 1;
            }
        }
        if (mEfp.IsLoading()) {
            loading = 1;
        }
        mLoading = loading;
    }
}

void ColliAttrManager::vf14() {}

// inferred: the first loop is an inline (ResetAll_unk; registers of its index). efp reuses the register
// of attr (assigned to attr itself).
// inferred: every entry with its own attribute (name invented)
static inline void ResetAll_unk(ColliAttrManager* self) {
    for (unsigned int i = 0; i < self->mEntries.mSize; i++) {
        self->fn_80183FFC(i, i);
    }
}

void ColliAttrManager::fn_80183D00(int id, int arg1, int arg2) {
    if (id == -1) {
        Release_unk();
        mEntries.Resize_unk(0x21, 0);
        ResetAll_unk(this);
        mLoading = 1;
    } else {
        Release_unk();
        mEfp.Destroy();
        mEntries.Resize_unk(0x10, 0);
        MapId_unk* attr = fn_8021771C(id, arg1, arg2);
        if (attr != 0) {
            for (unsigned int i = 0; i < mEntries.mSize; i++) {
                fn_80183FFC(i, attr->m74[i]);
            }
            attr = (MapId_unk*)attr->m6C;
            if (strcmp("", (const char*)attr) != 0) {
                mEfp.LoadRequest((const char*)attr);
            }
        } else {
            fn_80183FFC(0, 0x12);
            for (unsigned int i = 1; i < 0x10; i++) {
                fn_80183FFC(i, 0);
            }
        }
        mLoading = 1;
    }
}

// inferred: name of an effect (names invented)
struct EffName_unk {
    const char* mName;
};

// logica revisada 2026-12-23
void ColliAttrManager::fn_80183FFC(int index, int id) {
    // inferred: the manager through an alias of a local (r31, the first register given: 0x80184010)
    ColliAttrManager* manager;
    ColliAttrManager*& self = manager;
    self = this;
    ColliAttrEntry_unk* data = fn_8020B1E0(id);
    if (data != 0) {
        // inferred: name of the effect in a struct of one field (its address is computed from r3, the value just
        // returned, before mEntries is read, and mEff[0] is read again from data: 0x80184030, 0x80184054)
        EffName_unk name;
        name.mName = data->mEff;
        const char*& eff = name.mName;
        self->mEntries[index].mId = id;
        char path[0x20];
        sprintf(path, "/effect/%s", eff);
        if (data->mEff[0] != 0) {
            self->mEntries[index].mRes->LoadRequest(path);
        }
        for (int i = 0; i < 3; i++) {
            self->mEntries[index].mSe[i] = data->mSe[i];
        }
    }
}

// inferred: sound of an attribute (name invented)
inline atn::static_string<32>* ColliAttrManager::FindSe_unk(int id, int index) {
    for (unsigned int i = 0; i < mEntries.mSize; i++) {
        if (id == mEntries.mData[i].mId) {
            return &mEntries.mData[i].mSe[index];
        }
    }
    return 0;
}

atn::EffFile* ColliAttrManager::fn_801840D8(int id, int index) {
    for (unsigned int i = 0; i < mEntries.mSize; i++) {
        if (id == mEntries.mData[i].mId) {
            return &mEntries.mData[i].mRes[index];
        }
    }
    return 0;
}

void ColliAttrManager::fn_8018412C(const char* kind, CharaTask* chara, int useNode, int node, const atn::Vector3* ofs) {
    fn_80184188(fn_8020B27C(kind), chara, useNode, node, ofs);
}

// inferred: plays an effect at a position (name invented)
inline void ColliAttrManager::PlayEffect_unk(atn::EffFile* res, const atn::Vector3* pos, const atn::Vector3* rot,
                                             const ColorF_unk& color) {
    fn_80232B7C(this, 0);
    lbl_8087F3C0->fn_8023A680(res, -1, 0, 0, pos, rot, &color, 0, -1, 1, 1.0f);
}

void ColliAttrManager::fn_80184188(int index, CharaTask* chara, int useNode, int node, const atn::Vector3* ofs) {
    atn::Vector3 pos;
    atn::Vector3 rot = chara->mRot;
    atn::RenderManager* camera = atn::RenderManager::instance_;
    atn::Scene* info = camera->fn_800C122C(chara->mMotion.fn_80094F98());
    unsigned int r = ToU8_unk(info->m02C.r);
    unsigned int g = ToU8_unk(info->m02C.g);
    unsigned int b = ToU8_unk(info->m02C.b);
    unsigned int a = ToU8_unk(info->m02C.a);
    unsigned int argb = (b | (g << 8)) | ((a << 24) | (r << 16));
    atn::ColliResult_unk result;
    int attr = fn_80184864(&result, chara, useNode, node);
    if (attr >= 0 && (unsigned int)(attr - 0x1C) > 1) {
        // inferred: through the reference returned by operator= (a plain assignment swaps r4/r5 of the copy)
        atn::Vector3& p = (pos = result.m10 + *ofs);
        if ((unsigned int)(attr - 0x14) <= 1) {
            p.y = -chara->GetLens_unk()->mPlane.mDist * chara->GetLens_unk()->mPlane.mNormal.y + 0.01f;
        }
        if (attr == 0x1F) {
            pos.y += 1.0f;
        }
        if (mLoading == 0) {
            atn::EffFile* res = fn_801840D8(attr, index);
            if (res != 0) {
                PlayEffect_unk(res, &pos, &rot, ColorF_unk(argb));
            }
        }
    }
}

void ColliAttrManager::fn_80184548(const char* kind, CharaTask* chara, int useNode, int node, const atn::Vector3* ofs,
                                   int side, float volume) {
    int index = fn_8020B208(kind);
    if (mEnabled == 0) {
        return;
    }
    atn::ColliResult_unk result;
    int attr = fn_80184864(&result, chara, useNode, node);
    if (attr < 0) {
        return;
    }
    atn::Vector3 hit = result.m10 + *ofs;
    atn::Vector3 pos = hit;
    if (mLoading != 0) {
        return;
    }
    atn::static_string<32>* se = FindSe_unk(attr, index);
    if (se == 0) {
        se = FindSe_unk(0, index);
    }
    if (se == 0) {
        return;
    }
    const char* name = se->mStr;
    char buf[0x20];
    if (side != 0) {
        sprintf(buf, "%s%s", se->mStr, sSideSuffix[side]);
        name = buf;
    }
    atn::SoundRef sound = fn_800C344C(name, &pos, 0, -1, volume);
    atn::SoundManager* cfg = lbl_8087EFE8;
    if (cfg != 0) {
        // inferred: written out (the inline Rand01_unk schedules the 0.5f load earlier)
        sound.fn_800CB688(1.0f + (cfg->mRandomPitch * ((float)(rand() % 1001) / 1000.0f) - 0.5f * cfg->mRandomPitch), 0);
    }
}

void ColliAttrManager::fn_801847C0(CharaTask* chara) {
    if (mLoading == 0 && chara != 0 && mEfp.mResource != 0) {
        Color4f_unk color;
        atn::Vector3 rot;
        atn::Vector3 pos;
        rot.x = 0.0f;
        rot.y = 0.0f;
        rot.z = 0.0f;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        color.r = 1.0f;
        color.g = 1.0f;
        color.b = 1.0f;
        color.a = 1.0f;
        lbl_8087F3C0->fn_8023A8B4(&mEfp, &chara->mMotion, 0, pos, rot, color, -1, -1, 1, 1.0f);
    }
}


int ColliAttrManager::fn_80184864(atn::ColliResult_unk* result, CharaTask* chara, int useNode, int node) {
    atn::Vector3 from;
    atn::Vector3 to;
    if (useNode) {
        atn::Model* model = &chara->mMotion;
        atn::VecAssign_unk(from, NodePos_unk(model->GetNodeMtx_unk(model->fn_800928B0(node, 0))) + atn::Vector3(0.0f, 5.0f, 0.0f));
    } else {
        atn::VecAssign_unk(from, chara->mPos + atn::Vector3(0.0f, 5.0f, 0.0f));
    }
    to = from + atn::Vector3(0.0f, -15.0f, 0.0f);
    if (mForceAttr >= 0) {
        result->m10 = from;
        result->m10.y = 0.0f;
        return mForceAttr;
    }
    ColliManager_unk* colli = lbl_8087EE98;
    if (colli->fn_8004ED34(result, &from, &to, chara->fn_80179D44(), &chara->mColli, 0)) {
        if (result->m34 != 0) {
            return *(int*)result->m34;
        }
        return -1;
    }
    return -1;
}
