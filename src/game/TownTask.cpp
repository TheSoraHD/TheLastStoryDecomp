#include "game/PlayerManager.h"
#include "game/GameConfig_unk.h"
#include "atn/RenderSetting_unk.h"
#include "game/MapPartsLocatorSet.h"
#include "std/tree.h"
#include "game/TownTask.h"
#include "atn/Memory.h"
#include "atn/Csv.h"
#include "atn/LH_Binary.h"
#include "game/TownTpcLoader.h"
#include "std/string_members.h"
#include "atn/RenderManager.h"
#include "atn/Scene.h"
#include "atn/Light_unk.h"
#include "game/MapManager.h"
#include "game/MapArea.h"
#include "game/MapPartsArea.h"
#include "game/MapPartsRain.h"
#include "game/GameTask.h"

extern "C" MiniMapTask* fn_804A7EA4(atn::Task* parent, const char* path); // inferred: creates the minimap (game/MiniMapTask.cpp)
extern "C" GameTask* lbl_8087F430;

TownTask* lbl_8087FA20;

// inferred: allocates a tree node
inline TownNode_unk* TownAllocNode_unk() {
    TownNode_unk* node = (TownNode_unk*)::operator new(sizeof(TownNode_unk));
    if (node == 0) {
        __msl_error("Memory allocation failure");
    }
    return node;
}
// inferred: owner of a node being inserted (freed if the insertion fails); names invented
struct TownNodeHolder_unk {
    TownNodeHolder_unk(TownNode_unk** alloc, TownNode_unk* node) : mAlloc(alloc), mNode(node) {}
    TownNode_unk* Release_unk() {
        TownNode_unk* node = mNode;
        mNode = 0;
        return node;
    }
    ~TownNodeHolder_unk() {
        if (mNode != 0) {
            ::operator delete(mNode);
        }
    }
    TownNode_unk** mAlloc;
    TownNode_unk* mNode;
};

// inferred: creator of the task; not referenced (the task is created by another file), so the linker strips it,
// but its "" literal stays at the start of the string pool. Name invented.
TownTask* TownTask::Create_unk(atn::Task* parent, int type, int id, int subId) {
    return new ((MemoryTag)1, "", "", 0) TownTask(parent, type, id, subId);
}

TownTask::TownTask(atn::Task* parent, int type, int id, int subId)
    : MapTask(parent, type, id, subId), m120(0), m124(1), m128(0), m12C(2), m130(0), m134(50.0f), m138(0), m13C(0),
      m140(0.0f, 0.0f, 0.0f), m164(1.1f), m168(0.0f, 0.0f, 0.0f), m174(0), m178(0), mWidth(3), mHeight(3) {
    lbl_8087FA20 = this;
    mF8 = 1;
    m258 = fn_804A7EA4(this, "boot/minimap_town.csv");
}

// NONMATCHING: 26% - the tree erase is inlined one recursion level deeper here than in the original (the
// rest of the code is the same: vector, two trees, two strings, ResHandle)
TownTask::~TownTask() {
    lbl_8087FA20 = 0;
}

int TownTask::vf0C() {
    if (GetLoader_unk()->fn_80473F50() != 0) {
        return 0;
    }
    if (m120 == 0) {
        m120 = 1;
        fn_805B7B24();
        atn::MindowsFolder* group = m11C.Load("Town");
        group->fn_800874C8("Width", &mWidth, 1, 3, 1, 0, 0);
        group->fn_800874C8("Height", &mHeight, 1, 3, 1, 0, 0);
    }
    if (m128 != 0) {
        return 0;
    }
    if (m124 != 0) {
        fn_805B8DB4(1);
        m124 = 0;
    }
    if (MapTask::vf0C() != 0) {
        for (MapPartsBase* obj = mParts; obj != 0; obj = obj->mNext) {
            if (obj->mType == 4) {
                ((MapPartsLocatorSet*)obj)->fn_8049B780(atn::RenderManager::instance_->fn_800C16B4()); // inferred: type 4 is a locator set
            }
        }
        return 1;
    }
    return 0;
}

extern "C" PlayerManager* lbl_8087F8A0;

extern "C" atn::RenderConfig* lbl_8087EFA8;
inline const ColorMatrixParam_unk& TownGetE_unk(const atn::Scene& p) {
    return p.mColorMatrixSet != 0 ? p.mColorMatrix : lbl_8087EFA8->m324;
}

// inferred: helpers of vf10 (names invented)
static inline unsigned int AtMostOne_unk(unsigned int n) {
    if (n > 1) {
        n = 1;
    }
    return n;
}
static inline MapArea* AreaAt_unk(MapPartsArea* parts, unsigned int i) {
    return parts->mAreas[i];
}
// inferred: `i` is an index of the list
template <class A>
static inline bool IsIndex_unk(const A& list, int i) {
    return i >= 0 && i < (int)list.size();
}
// inferred: current area list of a map, as MapTask::GetArea_unk (the same code with the index in a local)
static inline MapPartsArea* GetMapArea_unk(MapTask* map) {
    if (map->mNextArea != 0 && map->mAreaIndex != map->m10C) {
        return map->mNextArea;
    }
    int i = map->mAreaIndex;
    if (map->IsAreaIndex_unk(i)) {
        return map->mAreas.mData[i];
    }
    return 0;
}
// inferred: the same for the town itself, with the index tested on the list
static inline MapPartsArea* GetTownArea_unk(TownTask* town) {
    if (town->mNextArea != 0 && town->mAreaIndex != town->m10C) {
        return town->mNextArea;
    }
    if (IsIndex_unk(town->mAreas, town->mAreaIndex)) {
        return town->mAreas.mData[town->mAreaIndex];
    }
    return 0;
}
static inline void SetBoxMax_unk(atn::RainBox_unk& box, const atn::Vector3& v) {
    box.mMax = v;
}
// inferred: copies the light, fog and effect settings of an area
static inline void CopyArea_unk(MapArea* dst, MapArea* src) {
    dst->mScene.mAmbient = src->mScene.mAmbient;
    dst->mScene.mLS = src->mScene.mLS;
    const atn::Light* light = ((const atn::Scene&)src->GetScene_unk()).GetLight(0);
    *dst->GetScene_unk().GetLight(0) = *light;
    dst->mScene.mFog = src->mScene.mFog;
    dst->mScene.mShadowSet = 1;
    dst->mScene.mShadow = src->mScene.mShadow;
    dst->mScene.SetGodRay_unk(src->mScene.mGodRay);
    dst->mScene.SetColorMatrix_unk(TownGetE_unk(src->mScene));
    dst->mScene.SetRain_unk(src->mScene.mRain);
    dst->mScene.SetHaze_unk(src->mScene.mHaze);
}
void TownTask::vf10() {
    m12C--;
    switch (m130) {
    case 0:
        m168 = atn::RenderManager::instance_->mCamera.mTarget;
        break;
    case 1:
        m168 = atn::RenderManager::instance_->mCamera.mPos;
        break;
    }
    if (lbl_8087F430 != 0 && (lbl_8087F430->mCamera.m7FC == 3 || lbl_8087F430->mCamera.m7FC == 4)) {
        m168 = lbl_8087F8A0->mHead->mPos;
    }
    if (lbl_8087F430 != 0 && lbl_8087F430->m54E4 != 8 && m12C < 0) {
        fn_805B8DB4(0);
    }
    MapTask::vf10();
    MapPartsArea* model = GetTownArea_unk(this);
    if (model != 0) {
        for (unsigned int i = 0; i < 9; i++) {
            TownBlock_unk& block = mBlocks[i];
            if (block.mX == 0 && block.mZ == 3) {
                continue;
            }
            if (block.mX == 0 && block.mZ == 4) {
                continue;
            }
            if (block.mX == 1 && block.mZ == 4) {
                continue;
            }
            if (block.mParts == 0 || !block.mParts->IsFlag_unk(2)) {
                continue;
            }
            MapPartsArea* parts = GetMapArea_unk(block.mParts);
            for (unsigned int j = 0; j < AtMostOne_unk(parts->mAreas.size()); j++) {
                MapArea* dst = parts->mAreas[j];
                CopyArea_unk(dst, model->mAreas[j]);
            }
        }
        if (mNextArea != 0) {
            for (unsigned int j = 0; j < mNextArea->mAreas.size(); j++) {
                atn::RainBox_unk box = mNextArea->mAreas[j]->mRainPart->mRain.mArea;
                atn::RainBox_unk old = box;
                atn::Vector3 size = box.mMax - box.mMin;
                box.mMin = m168 - size * 0.5f;
                SetBoxMax_unk(box, m168 + size * 0.5f);
                box.mMin.y = old.mMin.y;
                box.mMax.y = old.mMax.y;
                AreaAt_unk(mNextArea, j)->mRainPart->mRain.mArea = box;
            }
        }
    }
    if (atn::RenderManager::instance_->mScene->m074 == 0 && atn::RenderManager::instance_->fn_800C16B4()->GetLight_unk() != 0) {
        atn::RenderManager::instance_->fn_800C16B4()->GetLight_unk()->fn_800C18BC();
    }
}

// inferred: non-const reference (with a const one the vector is loaded before the store to m128)
void TownTask::fn_805B7B04(atn::Vector3& pos) {
    m128 = 0;
    m168 = pos;
}

void TownTask::vf14() {
    MapTask::vf14();
}

inline TownBlockList_unk::TownBlockList_unk() {
    for (int i = 0; i < 9; i++) {
        m[i] = -1;
    }
}
inline TownPair_unk::TownPair_unk(const int& key, const TownBlockList_unk& list) : mKey(key), mList(list) {}

inline TownPair_unk TownMakePair_unk(const int& key, const TownBlockList_unk& list) {
    return TownPair_unk(key, list);
}


// inferred: map::operator[] of the block trees (names invented)
inline TownPair_unk& TownTreeAt_unk(TownTree_unk* tree, const int& key, TownNode_unk*& found) {
    bool left;
    bool first;
    TownNode_unk* parent = tree->fn_805B80B0(&key, &found, &left, &first);
    TownPair_unk* pair;
    if (found == 0 || (pair = &found->mValue, pair->mKey < key)) {
        TownNode_unk* node =
            tree->fn_805B9838(parent, left, first, &TownPair_unk(key, TownBlockList_unk()));
        pair = &node->mValue;
    }
    return *pair;
}

extern "C" char lbl_8087D710[2]; // inferred: " " (field separators of the tab CSV)
extern "C" int strcmp(const char* a, const char* b);
extern "C" int atoi(const char* s);
extern "C" double strtod(const char* s); // inferred: called without the end pointer argument
extern "C" int sscanf(const char* s, const char* format, ...);

// inferred: reads a list of blocks ("xx_zz" fields up to an empty one) into a block tree (name invented)
static void ReadBlockList_unk(TownTask* town, atn::CsvTab& csv, TownTree_unk* tree) {
    const char* field = csv.fn_8005B9CC();
    int x = -1;
    int z = -1;
    TownNode_unk* found;
    TownBlockList_unk list;
    int i = 0;
    do {
        sscanf(field, "%02d_%02d", &x, &z);
        list.m[i++] = x + z * town->m138;
        field = csv.fn_8005B9CC();
    } while (strcmp("", field) != 0);
    TownTreeAt_unk(tree, list.m[0], found).mList = list;
}

// inferred: reads the town description (minimap csv already loaded at 0x58)
void TownTask::fn_805B7B24() {
    atn::CsvTab csv((const char*)GetBinary_unk()->fn_80470580(), GetBinary_unk()->fn_8047059C());
    csv.fn_8005BCE8(lbl_8087D710);
    do {
        const char* key = csv.fn_8005B9CC();
        if (strcmp(key, "MAPS") == 0) {
            m158 = csv.fn_8005B9CC();
        } else if (strcmp(key, "PATTERN") == 0) {
            m14C = csv.fn_8005B9CC();
        } else if (strcmp(key, "SIZE") == 0) {
            m138 = atoi(csv.fn_8005B9CC());
            m13C = atoi(csv.fn_8005B9CC());
            m134 = strtod(csv.fn_8005B9CC());
        } else if (strcmp(key, "ORIGIN") == 0) {
            m140.x = strtod(csv.fn_8005B9CC());
            m140.y = strtod(csv.fn_8005B9CC());
            m140.z = strtod(csv.fn_8005B9CC());
        } else if (strcmp(key, "BLOCKVIS") == 0) {
            ReadBlockList_unk(this, csv, &m230);
        } else if (strcmp(key, "BLOCKSHOW") == 0) {
            ReadBlockList_unk(this, csv, &m240);
        }
    } while (csv.fn_8005BBF8() != 0);
}

// inferred: lower bounds of the block coordinates (.sdata of this unit: zeros kept in .sdata with explicit_zero_data)
#pragma push
#pragma explicit_zero_data on
extern "C" int lbl_8087E6F8 = 0;
extern "C" int lbl_8087E6FC = 0;
#pragma pop

// inferred: clamp evaluating the lower bound twice (macro; name invented)
template <class T>
inline T TownClamp_unk(const T& x, const T& lo, const T& hi) {
    return x < lo ? lo : (x > hi ? hi : x);
}
#define TOWN_CLAMP(x, lo, hi) TownClamp_unk(x, lo, hi)

// inferred: finds where `key` goes in the tree: returns the parent node (or the end node) and sets the last
// node not greater than the key, the side and whether it is the leftmost position (names invented)
TownNode_unk* TownTreeBase_unk::fn_805B80B0(const int* key, TownNode_unk** found, bool* left, bool* first) {
    *found = 0;
    TownNode_unk* parent = (TownNode_unk*)&this->mRoot;
    TownNode_unk* node = this->mRoot;
    *left = true;
    *first = true;
    while (node != 0) {
        parent = node;
        if (*key < node->mValue.mKey) {
            node = node->mLeft;
            *left = true;
        } else {
            *found = node;
            node = node->mRight;
            *left = false;
            *first = false;
        }
    }
    return parent;
}

// inferred: block coordinates of a position, clamped to the town size
void TownTask::fn_805B8110(const atn::Vector3* pos, int* x, int* z) {
    float size = m134;
    float inv = 1.0f / size;
    atn::Vector3 d = *pos - m140;
    atn::Vector3 cell = d * inv;
    *x = (int)cell.x;
    *z = (int)cell.z;
    *x = TOWN_CLAMP(*x, lbl_8087E6F8, m138);
    *z = TOWN_CLAMP(*z, lbl_8087E6FC, m13C);
}

// inferred: center of a block
atn::Vector3 TownTask::fn_805B81F0(int x, int z) const {
    atn::Vector3 v;
    v.x = x * this->m134 + 0.5f * this->m134;
    v.y = 0.0f;
    v.z = z * this->m134 + 0.5f * this->m134;
    return v + this->m140;
}

extern "C" float PSVECSquareMag(const atn::Vector3* v);      // inferred: squared length

// inferred: tree::find of the block trees (names invented)
inline TownNode_unk* TownTreeFind_unk(TownTree_unk* tree, int key) {
    TownNode_unk* result = (TownNode_unk*)&tree->mRoot;
    TownNode_unk* node = tree->mRoot;
    while (node != 0) {
        if (!(node->mValue.mKey < key)) {
            result = node;
            node = node->mLeft;
        } else {
            node = node->mRight;
        }
    }
    if (result == (TownNode_unk*)&tree->mRoot || key < result->mValue.mKey) {
        result = (TownNode_unk*)&tree->mRoot;
    }
    return result;
}

// inferred: fills the list (macro: the elements are stored in order)
#define TOWN_SET(l, a0, a1, a2, a3, a4, a5, a6, a7, a8) \
    (l).m[0] = (a0);                                     \
    (l).m[1] = (a1);                                     \
    (l).m[2] = (a2);                                     \
    (l).m[3] = (a3);                                     \
    (l).m[4] = (a4);                                     \
    (l).m[5] = (a5);                                     \
    (l).m[6] = (a6);                                     \
    (l).m[7] = (a7);                                     \
    (l).m[8] = (a8)

// inferred: id of the block (x, z)
#define TOWN_ID(x, z) ((x) + (z) * this->m138)

// NONMATCHING: 98.5% - the -1 of the list gets r31 here and r27 in the original (the parameters are one
// register higher); tried other forms of the list constructor and of its declaration.
// inferred: blocks to show around the block (x, z): special cases of the town map near some positions, the
// BLOCKSHOW list of the block, or the blocks of the mWidth x mHeight area around it (names invented)
TownBlockList_unk TownTask::fn_805B827C(int x, int z, int special) {
    TownBlockList_unk list;
    if (special != 0 && lbl_8087F430 != 0 && lbl_8087F430->IsFlag_unk(2) && lbl_8087F430->m550C.m30 == 0) {
        atn::Vector3 v = this->m168 - atn::Vector3(104.0f, 0.0f, 235.0f);
        v.y = 0.0f;
        if (PSVECSquareMag(&v) < 900.0f && lbl_8087F430 != 0 && lbl_8087F430->fn_80370174(0x713)) {
            TOWN_SET(list, TOWN_ID(3, 2), TOWN_ID(2, 2), TOWN_ID(4, 2), TOWN_ID(2, 3), TOWN_ID(3, 3), -1, -1, -1, -1);
            return list;
        }
        v = this->m168 - atn::Vector3(186.0f, 0.0f, -893.0f);
        v.y = 0.0f;
        if (PSVECSquareMag(&v) < 2500.0f) {
            TOWN_SET(list, TOWN_ID(3, 0), TOWN_ID(2, 1), TOWN_ID(3, 1), TOWN_ID(4, 1), TOWN_ID(3, 2), -1, -1, -1, -1);
            return list;
        }
        v = this->m168 - atn::Vector3(-751.0f, 0.0f, -213.0f);
        v.y = 0.0f;
        if (PSVECSquareMag(&v) < 3600.0f) {
            TOWN_SET(list, TOWN_ID(1, 2), TOWN_ID(0, 1), TOWN_ID(1, 1), TOWN_ID(0, 2), TOWN_ID(1, 2), TOWN_ID(2, 2), -1, -1, -1);
            return list;
        }
        v = this->m168 - atn::Vector3(964.0f, 0.0f, 189.0f);
        v.y = 0.0f;
        if (PSVECSquareMag(&v) < 900.0f) {
            TOWN_SET(list, TOWN_ID(4, 2), TOWN_ID(4, 1), TOWN_ID(4, 3), TOWN_ID(5, 1), TOWN_ID(5, 2), TOWN_ID(5, 3), -1, -1, -1);
            return list;
        }
        v = this->m168 - atn::Vector3(698.0f, 0.0f, -409.0f);
        v.y = 0.0f;
        if (PSVECSquareMag(&v) < 900.0f) {
            TOWN_SET(list, TOWN_ID(4, 1), TOWN_ID(3, 1), TOWN_ID(3, 2), TOWN_ID(4, 2), TOWN_ID(5, 1), TOWN_ID(5, 2), -1, -1, -1);
            return list;
        }
    }
    if (this->m168.y < 45.0f) {
        if (x == 4 && z == 2) {
            TOWN_SET(list, TOWN_ID(4, 2), TOWN_ID(3, 1), TOWN_ID(3, 2), TOWN_ID(3, 3), TOWN_ID(4, 1), TOWN_ID(4, 3), TOWN_ID(5, 1), TOWN_ID(5, 2), TOWN_ID(2, 2));
            return list;
        }
    } else {
        if (x == 4 && z == 2) {
            atn::Vector3 c = fn_805B81F0(x, z);
            if (this->m168.x < c.x && this->m168.z > c.z) {
                TOWN_SET(list, TOWN_ID(4, 2), TOWN_ID(2, 2), TOWN_ID(3, 2), TOWN_ID(3, 3), TOWN_ID(4, 1), TOWN_ID(4, 3), TOWN_ID(2, 3), TOWN_ID(5, 2), TOWN_ID(5, 3));
                return list;
            }
        }
        if (x == 2 && z == 2) {
            atn::Vector3 c = fn_805B81F0(x, z);
            if (this->m168.x > c.x && this->m168.z < c.z) {
                TOWN_SET(list, TOWN_ID(2, 2), TOWN_ID(3, 0), TOWN_ID(1, 1), TOWN_ID(1, 2), TOWN_ID(2, 1), TOWN_ID(2, 3), TOWN_ID(3, 1), TOWN_ID(3, 2), TOWN_ID(3, 3));
                return list;
            }
        }
        if (x == 3 && z == 1) {
            atn::Vector3 d(480.0f, 0.0f, -521.0f);
            d.x -= this->m168.x;
            d.y -= this->m168.y;
            d.z -= this->m168.z;
            d.y = 0.0f;
            if (PSVECSquareMag(&d) < 22500.0f) {
                TOWN_SET(list, TOWN_ID(3, 1), TOWN_ID(5, 2), TOWN_ID(2, 1), TOWN_ID(2, 2), TOWN_ID(3, 0), TOWN_ID(3, 2), TOWN_ID(4, 1), TOWN_ID(4, 2), TOWN_ID(5, 1));
                return list;
            }
        }
        if (x == 4 && z == 3) {
            atn::Vector3 d(535.0f, 0.0f, 245.0f);
            d.x -= this->m168.x;
            d.y -= this->m168.y;
            d.z -= this->m168.z;
            d.y = 0.0f;
            if (PSVECSquareMag(&d) < 4900.0f) {
                TOWN_SET(list, TOWN_ID(4, 3), TOWN_ID(2, 2), TOWN_ID(3, 2), TOWN_ID(3, 3), TOWN_ID(4, 1), TOWN_ID(4, 2), TOWN_ID(2, 3), TOWN_ID(5, 2), TOWN_ID(5, 3));
                return list;
            }
        }
    }
    int key = TOWN_ID(x, z);
    TownNode_unk* node = TownTreeFind_unk(&this->m230, key);
    if (node != (TownNode_unk*)&this->m230.mRoot) {
        return node->mValue.mList;
    }
    list.m[0] = key;
    int* p = &list.m[1];
    for (int i = x - this->mWidth / 2; i <= x + this->mWidth / 2; i++) {
        if (i >= 0 && i < this->m138) {
            for (int j = z - this->mHeight / 2; j <= z + this->mHeight / 2; j++) {
                if (j >= 0 && j < this->m13C) {
                    if (i != x || j != z) {
                        *p++ = TOWN_ID(i, j);
                    }
                }
            }
        }
    }
    return list;
}


// inferred: the position is inside the area (name invented)
inline bool TownInside_unk(const atn::Vector3& pos, float minX, float maxX, float minZ, float maxZ) {
    if (pos.x >= minX && pos.x <= maxX && pos.z >= minZ && pos.z <= maxZ) {
        return true;
    }
    return false;
}

extern "C" GameConfig_unk* lbl_8087F0A8;
extern "C" int sprintf(char* s, const char* format, ...);
extern "C" int fn_8006AA20(const char* path); // inferred: the file exists
extern "C" void fn_800D2338(void* task); // inferred: deletes the task

// inferred: loads the blocks around the player (all of them with the debug setting); `reload` is set by
// vf0C on the first frame (the NPC loaders do not wait for the map part then)
void TownTask::fn_805B8DB4(int reload) {
    if (lbl_8087F0A8->mTownAllLoad != 0) {
        if (m124 == 0) {
            return;
        }
        for (int x = 0; x < 6; x++) {
            for (int z = 0; z < 5; z++) {
                char name[0x100];
                sprintf(name, m14C.data(), x, z);
                char path[0x100];
                sprintf(path, "%s/%s.map", m158.data(), name);
                if (fn_8006AA20(path) != 0) {
                    MapTask* parts = MapTask::SetTask(this, path);
                    if (parts != 0) {
                        parts->mF4 = 1;
                    }
                    if (lbl_8087F430 != 0) {
                        TownTpcLoader::fn_805B9B08(this, x, z, 0);
                    }
                }
            }
        }
        return;
    }
    int x;
    int z;
    fn_805B8110(&m168, &x, &z);
    if (m174 != x || m178 != z) {
        float maxZ;
        float maxX;
        float minZ;
        float minX;
        minX = m134 * (m174 - (m164 - 1.0f) / 2.0f) + m140.x;
        minZ = m134 * (m178 - (m164 - 1.0f) / 2.0f) + m140.z;
        maxX = m134 * m164 + minX;
        maxZ = m134 * m164 + minZ;
        if (!TownInside_unk(m168, minX, maxX, minZ, maxZ)) {
            m174 = x;
            m178 = z;
        }
    }
    for (int i = 0; i < 9; i++) {
        mBlocks[i].m00 = 0;
    }
    TownBlockList_unk list = fn_805B827C(m174, m178, reload);
    TownBlock_unk* blocks = mBlocks;
    for (int i = 0; i < 9; i++) {
        TownBlock_unk* block = &blocks[i];
        int id = block->mX + block->mZ * m138;
        for (int k = 0; k < 9; k++) {
            if (list.m[k] == -1) {
                break;
            }
            if (id == list.m[k]) {
                mBlocks[i].m00 = 1;
            }
        }
    }
    for (int i = 0; i < 9; i++) {
        TownBlock_unk* block = &blocks[i];
        if (block->m00 == 0 && block->mParts != 0) {
            fn_800D2338(block->mParts);
            block->mParts = 0;
            if (block->m10 != 0) {
                block->m10->fn_805B9D58();
                block->m10 = 0;
            }
        }
    }
    for (int k = 0; k < 9; k++) {
        int id = list.m[k];
        if (id < 0) {
            continue;
        }
        int bz = id / m138;
        int bx = id - bz * m138;
        if ((bx == 0 && bz == 3) || (bx == 0 && bz == 4) || (bx == 1 && bz == 4)) {
            continue;
        }
        bool loaded = false;
        for (int i = 0; i < 9; i++) {
            TownBlock_unk* block = &blocks[i];
            if (block->m00 != 0 && block->mZ == bz && block->mX == bx && block->mParts != 0) {
                loaded = true;
                break;
            }
        }
        if (loaded) {
            continue;
        }
        for (int i = 0; i < 9; i++) {
            TownBlock_unk* block = &blocks[i];
            if (block->m00 == 0) {
                char name[0x100];
                sprintf(name, m14C.data(), bx, bz);
                char path[0x100];
                sprintf(path, "%s/%s.map", m158.data(), name);
                if (fn_8006AA20(path) != 0) {
                    block->mX = bx;
                    block->mZ = bz;
                    block->m00 = 1;
                    block->mParts = MapTask::SetTask(this, path);
                    if (block->mParts != 0) {
                        block->mParts->mF4 = 1;
                    }
                    if (lbl_8087F430 != 0) {
                        block->m10 =
                            TownTpcLoader::fn_805B9B08(this, bx, bz, reload != 0 ? 0 : (atn::Task*)block->mParts);
                    }
                }
                break;
            }
        }
    }
    TownNode_unk* node = TownTreeFind_unk(&m240, m174 + m178 * m138);
    if (m174 == 4 && m178 == 3) {
        atn::Vector3 v(535.0f, 0.0f, 245.0f);
        v.x -= m168.x;
        v.y -= m168.y;
        v.z -= m168.z;
        v.y = 0.0f;
        if (PSVECSquareMag(&v) < 4900.0f) {
            node = (TownNode_unk*)&m240.mRoot;
        }
    }
    if (node != (TownNode_unk*)&m240.mRoot) {
        TownBlockList_unk& show = node->mValue.mList;
        for (int i = 0; i < 9; i++) {
            if (blocks[i].mParts != 0 && blocks[i].mParts->IsFlag_unk(2)) {
                blocks[i].mParts->FreezeTask();
            }
        }
        for (int k = 0; k < 9; k++) {
            int id = show.m[k];
            if (id < 0) {
                continue;
            }
            int bz = id / m138;
            int bx = id - bz * m138;
            for (int i = 0; i < 9; i++) {
                TownBlock_unk* block = &blocks[i];
                if (block->m00 != 0 && block->mZ == bz && block->mX == bx && block->mParts != 0) {
                    block->mParts->mFlags &= ~4;
                    break;
                }
            }
        }
    } else {
        for (int i = 0; i < 9; i++) {
            if (blocks[i].mParts != 0) {
                blocks[i].mParts->mFlags &= ~4;
            }
        }
    }
}

// inferred: nonzero when the position is in the town area (the block under it is flagged)
int TownTask::fn_805B96A8(const atn::Vector3* pos) {
    int x;
    int z;
    fn_805B8110(pos, &x, &z);
    if (x == 2 && z == 0) {
        return 1;
    }
    for (int i = 0; i < 9; i++) {
        TownBlock_unk* block = &mBlocks[i];
        if (block->mParts != 0 && block->mX == x && block->mZ == z) {
            return (block->mParts->mFlags >> 1) & 1;
        }
    }
    return 0;
}

// inferred: inserts a new node under `parent` (tree::insert); names invented
TownNode_unk* TownTreeBase_unk::fn_805B9838(TownNode_unk* parent, bool left, bool first, const TownPair_unk* value) {
    if (this->mSize == 0xFFFFFFFF) {
        __msl_error("tree::insert length error");
    }
    TownNodeHolder_unk holder(&this->mRoot, TownAllocNode_unk());
    new (&holder.mNode->mValue) TownPair_unk(*value);
    TownNode_unk* node = holder.Release_unk();
    node->mRight = 0;
    node->mLeft = 0;
    new (&node->mParent) TownNode_unk*(parent);
    if (left) {
        parent->mLeft = node;
    } else {
        parent->mRight = node;
    }
    this->mSize++;
    std::__red_black_tree_void::balance_insert((std::__tree_node_base_void*)node, (std::__tree_node_base_void*)this->mRoot);
    if (first) {
        this->mBegin = node;
    }
    return node;
}

inline void TownFreeNode_unk(TownNode_unk* node) {
    ::operator delete(node);
}

// inferred: empty assert of the debug build (counts against the inlining budget, as AUDIOMAP_ASSERT of
// atn/AudioDevice.cpp)
#define TOWNTREE_ASSERT(x) ((void)(x))

// inferred: frees a subtree (inlined into itself; same code as AudioMap_unk::Destroy of atn/AudioDevice)
void TownTreeBase_unk::fn_805B99A8(TownNode_unk* node) {
    if (node->mLeft != 0) {
        TOWNTREE_ASSERT(node->mLeft->mParent == node);
        fn_805B99A8(node->mLeft);
    }
    if (node->mRight != 0) {
        TOWNTREE_ASSERT(node->mRight->mParent == node);
        fn_805B99A8(node->mRight);
    }
    delete node;
}
