#include "gmk/RandomItem.h"
#include "atn/SoundRef.h"
#include "atn/ColliManager_unk.h"
#include "game/CharaManager.h"
#include "game/CharaTask.h"
#include "atn/Csv.h"
#include "atn/Memory.h"
#include "game/CharaStatus.h"
#include "atn/DrawHelper.h"
#include "atn/RenderManager.h"
#include "game/GameTask.h"
#include "game/GameScene.h"
#include "game/GameUI.h"
#include "game/Inventory.h"
#include "game/PopupTask.h"
#include "game/GameSceneFind_unk.h"
#include "atn/EffectManager.h"

extern "C" int strcmp(const char* a, const char* b);
extern "C" int atoi(const char* s);
extern "C" char lbl_8087D710[2]; // inferred: field separators of the tab CSV
extern "C" float fn_800DC288(const char* s); // inferred: string to float
extern "C" void PSMTXRotRad(Mtx m, char axis, float rad);
extern "C" void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
extern "C" atn::Vector3 lbl_807C7030; // inferred: zero vector
extern "C" GameTask* lbl_8087F430;
extern "C" CharaManager<PlayerTask>* lbl_8087F8A0; // inferred: player manager
extern "C" int rand();
extern "C" atn::EffectManager* lbl_8087F3C0;
extern "C" void fn_80232B7C(const void* owner, int group);
struct RandomTable_unk;
extern "C" RandomTable_unk* fn_8021D720(int level, int id); // inferred: random table of a level and id
extern "C" bool fn_8021D770(RandomTable_unk* table, int* item, char* name, int index); // inferred: random item
extern "C" float PSVECSquareMag(const atn::Vector3* v); // inferred: squared length
struct ColliManager_unk;
extern "C" ColliManager_unk* lbl_8087EE98; // inferred: collision world
// inferred: sphere and oriented box of the collision tests
#include "atn/Sphere.h"
typedef atn::Sphere RandomItemSphere_unk;
struct RandomItemBox_unk {
    atn::Vector3 mSize;    // inferred: half size
    atn::Matrix3x4 mMtx;
};
extern "C" int fn_80051CD8(const RandomItemSphere_unk* sphere, const RandomItemBox_unk* box); // inferred: sphere in box
// inferred: debug drawing (lbl_8087EEB0)
extern "C" void PSMTXMultVec(const Mtx m, const atn::Vector3* src, atn::Vector3* dst);
extern "C" void PSVECNormalize(const atn::Vector3* src, atn::Vector3* dst);
extern "C" int fn_80051B70(const atn::Vector3* line, const RandomItemSphere_unk* sphere); // inferred: segment hits sphere
extern "C" atn::SoundRef fn_800C31F4(const char* name, int arg2, int arg3, float volume); // inferred: 2D sound
extern "C" int fn_8021E4E4(int* itemId, int* num, int id, unsigned int flags);
extern "C" int fn_80450B60(int item);
struct ItemParamEntry_unk; // db/ItemParam_unk.h
extern "C" ItemParamEntry_unk* fn_80211480(int id); // inferred: item data
extern "C" bool fn_80216AFC(const char* name, int* type, int* map, int* point); // inferred: parses a map id
class BattleTask;
extern "C" BattleTask* lbl_8087F048; // inferred: the battle manager

// inferred: sounds of the item (found, taken)
static const char* const sSounds_unk[] = {"SE_UICOM_011", "SE_UICOM_008"};

// inferred: map of the items being added to the inventory (name invented)
inline void SetSource_unk(Inventory* inv, int set, int type, int map, int point) {
    inv->mDB14 = set;
    inv->mDB18 = type;
    inv->mDB1C = map;
    inv->mDB20 = point;
    inv->mDB24 = 0;
    inv->mDB28 = 0;
}

// inferred: camera modes in which the player looks around (as CanLook_unk of game/GameEventScript.cpp)
static inline bool IsLookMode_unk(int mode) {
    return mode == 3 || mode == 1 || mode == 4;
}

static inline bool IsLook2_unk(int m) {
    int mode = m;
    return mode == 3 || mode == 1 || mode == 4;
}
// inferred: the item can be seen from `eye` (a ray to the near side of its sphere hits nothing; name
// invented)
inline void PlayItem_unk(atn::EffectManager* mgr, atn::EfpFile* efp, const atn::Vector3& pos) {
    mgr->fn_8023A8B4(efp, 0, 0, pos, lbl_807C7030, EffectColor_unk(1.0f, 1.0f, 1.0f, 1.0f), -1, -1, 1, 1.0f);
}
// inferred: helpers of fn_804348C4 (levels of inline from the stack and the registers of the original; names invented)
static inline RandomItemSphere_unk SphereOf_unk(const gmk::RandomItem* self) {
    RandomItemSphere_unk s;
    s.mCenter = self->m154;
    s.mRadius = self->m120;
    return s;
}
inline float Distance_unk(const atn::Vector3& a, const atn::Vector3& b) {
    return PSVECMag(&(a - b));
}
static inline void VecPut_unk(atn::Vector3& d, const atn::Vector3& v) {
    d = v;
}
inline int CanSee_unk(const atn::Vector3& eye, const RandomItemSphere_unk& sphere) {
    atn::Vector3 line[2];
    VecPut_unk(line[0], eye);
    line[1] = sphere.mCenter;
    atn::Vector3 d = line[1] - line[0];
    float radius = sphere.mRadius;
    float len = PSVECMag(&d);
    if (!((float)__fabs(len) < 1.1920929e-7f)) {
        line[1] -= line[0];
        PSVECNormalize(&line[1], &line[1]);
        line[1] *= len - radius;
        line[1] += line[0];
    }
    return lbl_8087EE98->fn_8004ECC0(0, &line[0], &line[1], 0x80000010, 0, 0) == 0;
}

// inferred: two inline levels for the matrix copy (the order of the hoisted addresses of vf14; found by
// regperm, permuta-20261207; name invented)
inline void MtxCopy_unk(Mtx dst, const Mtx src) {
    __MtxCopy(dst, src);
}
static inline void CopyMtx_unk(const Mtx src, Mtx dst) {
    MtxCopy_unk(dst, src);
}
inline void SetTrans_unk(atn::Matrix3x4& m, const atn::Vector3& v) {
    m.m[0][3] = v.x;
    m.m[1][3] = v.y;
    m.m[2][3] = v.z;
}
inline void SetLocTrans_unk(atn::Matrix3x4& m, const gmk::RandomItemLoc_unk& loc) {
    atn::Vector3 off(0.0f, loc.mSize.y, 0.0f);
    SetTrans_unk(m, loc.mPos + off);
}
// inferred: matrix of a place: rotation around y, then the position raised by half the box
inline void MakeLocMtx_unk(atn::Matrix3x4& m, const gmk::RandomItemLoc_unk& loc) {
    Mtx t;
    Mtx r;
    m.SetIdentity();
    PSMTXRotRad(r, 'y', loc.mRotY);
    PSMTXConcat(m.m, r, t);
    __MtxCopy(m.m, t);
    atn::Vector3 off(0.0f, loc.mSize.y, 0.0f);
    SetTrans_unk(m, loc.mPos + off);
}

namespace gmk {

GimmickCommon* RandomItem::fn_80432CF0(atn::Task* parent, int id, int arg) {
    if (parent != 0) {
        return new ((MemoryTag)12, "", "", 0) RandomItem(parent, id, arg);
    }
    return 0;
}

RandomItem::RandomItem(atn::Task* parent, int id, int arg)
    : GimmickCommon(parent, id, arg), m118(0), m11C(0), m120(10.0f), m124(0), m128(0), m144(0), m148(0), m14C(0),
      m150(0), m154(0.0f, 0.0f, 0.0f), m160(0), m164(5), m168(0), m260(0) {
    m54 = 0;
    mAnime.fn_8044D9BC(this);
}

RandomItem::~RandomItem() {}

int RandomItem::vf0C() {
    return fn_803EC91C() == 0;
}

void RandomItem::Start() {
    m54 = 1;
    GameScene* table = lbl_8087F430 != 0 ? lbl_8087F430->m10D8 : 0;
    if (table == 0) {
        return;
    }
    gs::MovePoint* point;
    int n = table->m74;
    for (unsigned int i = 0; i < mDrops.mSize; i++) {
        RandomItemDrop_unk& drop = mDrops[i];
        for (int j = 1; j <= n; j++) {
            point = &table->m98.mData[j - 1];
            RandomItemSphere_unk sphere;
            sphere.mCenter = point->mPos;
            sphere.mRadius = 0.5f * point->m14;
            for (unsigned int k = 0; k < drop.mLocs.mSize; k++) {
                RandomItemLoc_unk& loc = drop.mLocs[k];
                RandomItemBox_unk box;
                MakeLocMtx_unk(box.mMtx, loc);
                box.mSize = loc.mSize;
                if (fn_80051CD8(&sphere, &box) != 0) {
                    drop.mPoints.push_back(point);
                    break;
                }
            }
        }
    }
}

void RandomItem::vf10() {
    if (m54 == 0) {
        m118 = 0;
        if (m11C != 0) {
            fn_80435684(0);
        }
    } else {
        fn_8043465C();
        fn_804348C4();
    }
}

void RandomItem::vf14() {
    if (m128 == 0) {
        return;
    }
    if ((unsigned int)(m11C - 2) <= 1) {
        lbl_8087EEB0->fn_80063D3C(m154, 3.0f, 0.0f, 0xFFFFFF00);
    }
    for (unsigned int i = 0; i < mDrops.mSize; i++) {
        RandomItemDrop_unk* drop = &mDrops[i];
        unsigned int color = 0xFFFFAA00;
        if (drop != m144) {
            color = 0x66FFAA00;
        }
        for (unsigned int j = 0; j < drop->mLocs.mSize; j++) {
            RandomItemLoc_unk& loc = drop->mLocs[j];
            atn::Matrix3x4 mtx;
            Mtx r;
            Mtx t;
            mtx.SetIdentity();
            PSMTXRotRad(r, 'y', loc.mRotY);
            PSMTXConcat(mtx.m, r, t);
            CopyMtx_unk(t, mtx.m);
            SetLocTrans_unk(mtx, loc);
            lbl_8087EEB0->fn_800629F0(lbl_807C7030, loc.mSize, 0.0f, color, &mtx);
        }
    }
}

int RandomItem::vf1C() {
    if (mEfp.IsLoading() != 0 || mEfpItem.IsLoading() != 0 || mEfpGet.IsLoading() != 0) {
        return 1;
    }
    return mAnime.fn_8044E1BC() != 0;
}

void RandomItem::vf20() {
    atn::CsvTab csv((const char*)mBinary.fn_80470580(), mBinary.fn_8047059C());
    csv.fn_8005BCE8(lbl_8087D710);
    do {
        const char* field = csv.fn_8005B9CC();
        if (field[0] == ';') {
            continue;
        }
        if (strcmp(field, "EFP") == 0) {
            mEfp.LoadRequest(csv.fn_8005B9CC());
        } else if (strcmp(field, "EFP_ITEM") == 0) {
            mEfpItem.LoadRequest(csv.fn_8005B9CC());
        } else if (strcmp(field, "EFP_GET") == 0) {
            mEfpGet.LoadRequest(csv.fn_8005B9CC());
        } else if (strcmp(field, "DROP") == 0) {
            m120 = fn_800DC288(csv.fn_8005B9CC());
            m124 = atoi(csv.fn_8005B9CC());
        } else if (strcmp(field, "ITEM") == 0) {
            RandomItemDrop_unk drop;
            drop.mId = atoi(csv.fn_8005B9CC());
            drop.m04 = atoi(csv.fn_8005B9CC());
            drop.m818 = fn_800DC288(csv.fn_8005B9CC());
            drop.m81C = atoi(csv.fn_8005B9CC());
            drop.m820 = atoi(csv.fn_8005B9CC());
            drop.m824 = atoi(csv.fn_8005B9CC());
            drop.m828 = atoi(csv.fn_8005B9CC());
            drop.m82C = atoi(csv.fn_8005B9CC());
            mDrops.push_back(drop);
        } else if (strcmp(field, "LOC") == 0) {
            int id = atoi(csv.fn_8005B9CC());
            for (unsigned int i = 0; i < mDrops.mSize; i++) {
                RandomItemDrop_unk& drop = mDrops[i];
                if (id == drop.mId) {
                    RandomItemLoc_unk loc;
                    loc.mPos.x = fn_800DC288(csv.fn_8005B9CC());
                    loc.mPos.y = fn_800DC288(csv.fn_8005B9CC());
                    loc.mPos.z = fn_800DC288(csv.fn_8005B9CC());
                    loc.mRotY = 0.017453292f * fn_800DC288(csv.fn_8005B9CC());
                    loc.mSize.x = fn_800DC288(csv.fn_8005B9CC());
                    loc.mSize.y = fn_800DC288(csv.fn_8005B9CC());
                    loc.mSize.z = fn_800DC288(csv.fn_8005B9CC());
                    drop.mLocs.push_back(loc);
                    break;
                }
            }
        }
    } while (csv.fn_8005BBF8() != 0);
}

int RandomItem::vf40(GimmickMsg_unk* msg) {
    if (msg == 0) {
        return 0;
    }
    return m54 = msg->mType;
}

void RandomItem::vf70(int state) {
    GimmickMsg_unk msg(state);
    vf40(&msg);
}

// inferred: picks the entry whose places contain the player and switches the item on or off
void RandomItem::fn_8043465C() {
    if (lbl_8087F8A0 == 0 || lbl_8087F8A0->mHead == 0) {
        return;
    }
    CharaTask* player = (CharaTask*)lbl_8087F8A0->mHead;
    if (m54 == 0) {
        return;
    }
    if ((m11C == 2 && m168 != 0) || m11C == 3) {
        return;
    }
    RandomItemSphere_unk sphere;
    sphere.mCenter = player->m614;
    sphere.mRadius = player->m620;
    RandomItemDrop_unk* prev = m144;
    m144 = 0;
    for (unsigned int i = 0; i < mDrops.mSize; i++) {
        RandomItemDrop_unk& drop = mDrops[i];
        for (unsigned int k = 0; k < drop.mLocs.mSize; k++) {
            RandomItemLoc_unk& loc = drop.mLocs[k];
            RandomItemBox_unk box;
            MakeLocMtx_unk(box.mMtx, loc);
            box.mSize = loc.mSize;
            if (fn_80051CD8(&sphere, &box) != 0) {
                m144 = &drop;
                break;
            }
        }
        if (m144 != 0) {
            break;
        }
    }
    if (prev != m144) {
        if (m144 != 0) {
            if (m11C != 4) {
                fn_80435684(1);
            }
        } else if (m11C != 0) {
            fn_80435684(0);
        }
    }
}

// inferred: update of the item by state: 1 waits, 2 is shown (looked at through the camera it is found:
// the HUD frames it and it goes to 3), 3 is picked up near the player (item, popup and effect), until
// the count of the entry is reached (4)
// logica revisada 2026-12-23
void RandomItem::fn_804348C4() {
    if (m144 == 0 || m54 == 0) {
        if (m11C != 0) {
            fn_80435684(0);
        }
        return;
    }
    GameCamera& camera = lbl_8087F430->mCamera;
    if (!IsLookMode_unk(camera.m7FC)) {
        camera.m858 = 0;
        camera.m838 = 0;
    }
    switch (m11C) {
    case 1:
        if (--m148 <= 0) {
            fn_80435684(2);
        }
        break;
    case 2: {
        if (m168 == 0) {
            fn_80435684(2);
            break;
        }
        if (IsLook2_unk(camera.m7FC)) {
            atn::Vector3 line[2];
            line[0] = camera.mCamera.mPos;
            line[1] = camera.mCamera.mTarget;
            line[1] -= line[0];
            PSVECNormalize(&line[1], &line[1]);
            line[1] *= 800.0f;
            line[1] += line[0];
            RandomItemSphere_unk item = SphereOf_unk(this);
            RandomItemSphere_unk sphere = item;
            float dist = Distance_unk(sphere.mCenter, camera.mCamera.mPos);
            atn::Vector3 lo(-item.mRadius, -item.mRadius, 0.0f);
            atn::Vector3 hi(item.mRadius, item.mRadius, 0.0f);
            atn::Matrix3x4 rot = camera.mCamera.mInvView;
            rot.m[0][3] = 0.0f;
            rot.m[1][3] = 0.0f;
            rot.m[2][3] = 0.0f;
            PSMTXMultVec(rot.m, &lo, &lo);
            PSMTXMultVec(rot.m, &hi, &hi);
            atn::Vector3 p1 = item.mCenter + lo;
            p1 = atn::RenderManager::instance_->GetScreenPosition(p1);
            atn::Vector3 p2 = item.mCenter + hi;
            p2 = atn::RenderManager::instance_->GetScreenPosition(p2);
            atn::Vector2_unk center(0.5f * (p1.x + p2.x), 0.5f * (p1.y + p2.y));
            atn::Vector2_unk size(0.5f * atn::Abs_unk(p1.x - p2.x), 0.5f * atn::Abs_unk(p1.y - p2.y));
            size.x += 12.0f;
            size.y += 12.0f;
            int found = 0;
            if (fn_80051B70(line, &sphere) != 0 && CanSee_unk(line[0], sphere)) {
                found = 1;
                lbl_8087F490->fn_803E6ADC(item.mCenter + lo, item.mCenter + hi);
                GameScene* scene = lbl_8087F430->m10D8;
                GameUI* ui = lbl_8087F490;
                ui->fn_803E3BE8(scene->fn_803CC6B4(m124 + rand() % 4), 0, 0.0f);
                fn_800C31F4(sSounds_unk[0], 0, -1, 1.0f);
                camera.fn_8037F6D8(&m154);
                fn_80435684(3);
            }
            if (!found && dist < 800.0f && CanSee_unk(line[0], sphere)) {
                atn::Vector3 at(center.x, center.y, p1.z);
                lbl_8087F490->fn_803E3050(item.mCenter, at, size, dist);
            }
        }
        if (--m14C <= 0) {
            fn_80435684(4);
        }
        break;
    }
    case 3:
        if (lbl_8087F8A0 != 0 && lbl_8087F430 != 0 && Inventory::instance_ != 0 && lbl_8087F048 != 0) {
            CharaTask* player = (CharaTask*)lbl_8087F8A0->mHead;
            if (PSVECSquareMag(&(m154 - player->mPos)) < 56.25f) {
                m168 = 0;
                m160++;
                atn::Vector3 pos = m154 + atn::Vector3(0.0f, 13.0f, 0.0f);
                fn_80232B7C(this, 1);
                PlayItem_unk(lbl_8087F3C0, &mEfpGet, m154);
                if (lbl_8087F8A8 != 0) {
                    PopupEntry_unk e;
                    e.m10 = 9;
                    e.m94 = (PopupAnime_unk*)lbl_8087F8A8->fn_8054E528((unsigned int)player, m160);
                    if (m160 >= m164) {
                        e.m84 = 100;
                    }
                    PopupAnime_unk* anime = e.m94;
                    e.m04 = anime->mTask->mData.mEndFrame;
                    e.m60 = pos;
                    e.m84 = m160;
                    lbl_8087F8A8->fn_8054E0FC(&e);
                }
                RandomTable_unk* table = fn_8021D720(lbl_8087F430->m10D0, m144->m04);
                char name[0x10];
                memset(name, 0, sizeof(name));
                int item;
                int id;
                int count;
                if (table != 0 && fn_8021D770(table, &item, name, m160 - 1) && item > 0 &&
                    fn_8021E4E4(&id, &count, item, 1)) {
                    int first = fn_80450B60(id);
                    if (Inventory::instance_ != 0) {
                        int type = -1;
                        int map = -1;
                        int point = -1;
                        if (fn_80216AFC(name, &type, &map, &point)) {
                            SetSource_unk(Inventory::instance_, 1, type, map, point);
                        }
                        (Inventory::instance_)->fn_80445130(&id, &count, 0);
                        SetSource_unk(Inventory::instance_, 0, -1, -1, -1);
                    }
                    ItemParamEntry_unk* data = fn_80211480(id);
                    if (data != 0) {
                        int rare = 0;
                        int chance = Inventory::instance_->fn_80448F9C(id);
                        if (chance > rand() % 100) {
                            rare = 1;
                        }
                        mAnime.fn_8044E418(&pos, 25, 25, data, count, rare, 0);
                        if (mAnime.fn_8044E610() != 0 && first != 0) {
                            mAnime.fn_8044E644();
                        }
                        m260 = 1;
                    }
                }
                if (m160 < m164) {
                    fn_80435684(2);
                } else {
                    fn_80435684(4);
                }
            }
        }
        if (--m150 <= 0) {
            fn_80435684(4);
        }
        break;
    }
    if (mAnime.IsBusy_unk() || mAnime.IsState56_unk()) {
        mAnime.fn_8044F434();
    }
    if (m260 != 0 && !mAnime.IsBusy_unk()) {
        mAnime.fn_80450778();
        GameUI* ui;
        if ((ui = lbl_8087F490) != 0) {
            ui->fn_803E5E64(mAnime.fn_80450A5C(), mAnime.m24, mAnime.mFlag30);
        }
        m260 = 0;
        atn::SoundRef sound = fn_800C31F4(sSounds_unk[1], 0, -1, 1.0f);
        float pitch = 1.0f;
        for (int n = m160 - 1; n > 0; n--) {
            pitch *= 1.122462f;
        }
        sound.fn_800CB688(pitch < 2.0f ? pitch : 2.0f, 0);
    }
    m118 = camera.m7FC;
}

// inferred: state change of the item (0 off, 1 waiting, 2 shown, 3 taken, 4 done)
void RandomItem::fn_80435684(int state) {
    switch (state) {
    case 0:
        m11C = state;
        m168 = 0;
        if (lbl_8087F3C0 != 0) {
            lbl_8087F3C0->fn_80239DAC(this, 0, 0);
        }
        break;
    case 1:
        m11C = state;
        m148 = m144->m81C;
        if (m144->m820 > 0) {
            m148 += rand() % m144->m820;
        }
        m160 = 0;
        m168 = 0;
        if (lbl_8087F3C0 != 0) {
            lbl_8087F3C0->fn_80239DAC(this, 0, 0);
        }
        break;
    case 2:
        m11C = state;
        if (lbl_8087F3C0 != 0) {
            lbl_8087F3C0->fn_80239DAC(this, 0, 0);
        }
        if (fn_80435908() != 0) {
            m168 = 1;
            m14C = m144->m824;
            if (lbl_8087F3C0 != 0) {
                lbl_8087F3C0->mSystem.mLayer = 1;
                fn_80232B7C(this, 0);
                lbl_8087F3C0->fn_8023A8B4(&mEfp, 0, 0, m154, lbl_807C7030, EffectColor_unk(1.0f, 1.0f, 1.0f, 1.0f), -1, -1, 1, 1.0f);
                lbl_8087F3C0->mSystem.mLayer = 0;
            }
        }
        break;
    case 3:
        m11C = state;
        m150 = m144->m828 - m144->m82C * m160;
        m168 = 1;
        if (lbl_8087F3C0 != 0) {
            lbl_8087F3C0->fn_80239DAC(this, 0, 0);
            lbl_8087F3C0->mSystem.mLayer = 1;
            fn_80232B7C(this, 0);
            lbl_8087F3C0->fn_8023A8B4(&mEfpItem, 0, 0, m154, lbl_807C7030, EffectColor_unk(1.0f, 1.0f, 1.0f, 1.0f), -1, -1, 1, 1.0f);
            lbl_8087F3C0->mSystem.mLayer = 0;
        }
        break;
    case 4:
        m11C = state;
        m168 = 0;
        if (lbl_8087F3C0 != 0) {
            lbl_8087F3C0->fn_80239DAC(this, 0, 0);
        }
        break;
    }
}

} // namespace gmk

// inferred: helpers of fn_80435908 (the size is read twice, the second time into the saved register that
// survives rand(); names invented)
template <class T> inline const unsigned int& SizeR_unk(const T& v) { return v.mSize; }
inline unsigned int Rand_unk(unsigned int n) {
    return rand() % n;
}
// inferred: the point at `center` can be seen from `eye` (as CanSee_unk; name invented)
inline int SeePoint_unk(const atn::Vector3& eye, const atn::Vector3& center, float radius) {
    atn::Vector3 line[2];
    VecPut_unk(line[0], eye);
    line[1] = center;
    atn::Vector3 d = line[1] - line[0];
    float len = PSVECMag(&d);
    if (!(atn::Abs_unk(len) < 1.1920929e-7f)) {
        line[1] -= line[0];
        PSVECNormalize(&line[1], &line[1]);
        line[1] *= len - radius;
        line[1] += line[0];
    }
    return lbl_8087EE98->fn_8004ECC0(0, &line[0], &line[1], 0x80000010, 0, 0) == 0;
}

// inferred: places the item at a random route point of the current entry that is between half the
// range and the range from the player and can be seen from it (nonzero when one was found)
int gmk::RandomItem::fn_80435908() {
    this->m154.x = 0.0f;
    this->m154.y = 0.0f;
    this->m154.z = 0.0f;
    if (this->m144 == 0 || lbl_8087F8A0 == 0 || lbl_8087F430 == 0) {
        return 0;
    }
    RandomTable_unk* table = fn_8021D720(lbl_8087F430->m10D0, this->m144->m04);
    if (table == 0) {
        return 0;
    }
    int id;
    if (!fn_8021D770(table, &id, 0, 0)) {
        return 0;
    }
    if (id <= 0) {
        return 0;
    }
    CharaTask* player = (CharaTask*)lbl_8087F8A0->mHead;
    atn::FixedArray_unk<gs::MovePoint*, 0x200> points;
    for (unsigned int i = 0; i < this->m144->mPoints.mSize; i++) {
        gs::MovePoint* point = this->m144->mPoints[i];
        atn::Vector3 d = point->mPos - player->mPos;
        float distSq = PSVECSquareMag(&d);
        float range = this->m144->m818;
        if (!((0.5f * range) * (0.5f * range) < distSq) || !(distSq < range * range)) {
            continue;
        }
        if (SeePoint_unk(player->mPos + atn::Vector3(0.0f, 3.0f, 0.0f), point->mPos, 0.5f * point->m14)) {
            points.push_back(point);
        }
    }
    const unsigned int& n = points.size();
    if (SizeR_unk(points) != 0) {
        this->m154 = points[Rand_unk(n)]->mPos;
        return 1;
    }
    return 0;
}

// inferred: the item is waiting to be taken (called by GameScene with the gimmick found by
// GimmickManager::fn_803EEE10; name unknown)
int gmk::RandomItem::fn_80435CBC() {
    if (this->m11C == 2 && this->m168 != 0) {
        return 1;
    }
    return 0;
}
