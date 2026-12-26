// atn/Motion_unk.cpp (file name invented): cache of the map models loaded from a csv list
// ("FOLDER", "MODEL", "MODEL_LOD"), the out-of-line members of atn::LH_Motion and the motion
// helpers of the models (pose of a node, MotionPose_unk, atn::MotionCommandData). The motion banks
// (0x800A0A68-0x800A2978) are another file: atn/MotionBank_unk.cpp.
#include "atn/Csv.h"
#include "atn/MotionData_unk.h"
#include "atn/Model_unk.h"
#include "atn/MotionCmd_unk.h"
#include "atn/MotionModelRes_unk.h"
#include "atn/LH_Binary.h"
#include "atn/LH_Motion.h"
#include "atn/MotionSlot_unk.h"
#include "atn/Light_unk.h"
#include "atn/Memory.h"
#include "game/MotionCmdData_unk.h"
#include "gmk/MapLift.h"
#include "std/string.h"
#include "std/string_members.h"
#include "std/vector.h"
#include "std/tree.h"
#include "nw4r/math/triangular.h"

extern "C" {
unsigned long strlen(const char* s);
int strcmp(const char* a, const char* b);
int sprintf(char* buf, const char* fmt, ...);
}
extern "C" unsigned int fn_800DC6B4(const char* s); // inferred: string hash
extern "C" float fn_800DC288(const char* s);         // inferred: atof

// inferred: file name and folder of a path
extern "C" std::basic_string<char> fn_8006B174(const std::basic_string<char>& path);
std::basic_string<char> fn_8006B0C8(const std::basic_string<char>& path);



#include "atn/MapModelCache_unk.h"


// inferred: all the map models
static std::vector<MapModelCache_unk*>& GetMapModels_unk() {
    static std::vector<MapModelCache_unk*> sModels;
    return sModels;
}

// inferred: push_back of the map models, the pieces of std/vector.h with the size of the new storage in a local of the
// caller. The original allots the new storage (r25, 0x8009FD10) behind the constants of the loops; with the size in a temporary
// of the inline it has one neighbour more and takes r31. Names invented.
static inline void AppendModel_unk(std::__vec_split_unk<MapModelCache_unk*>& buf, MapModelCache_unk* const& model,
                                   unsigned int& index) {
    index = buf.mSize;
    buf.begin()[index] = model;
    buf.mSize = index + 1;
}
static inline void GrowModels_unk(std::vector<MapModelCache_unk*>& list, MapModelCache_unk* const& model,
                                  unsigned int& index) {
    std::__vec_split_unk<MapModelCache_unk*> buf(&list.mCap);
    std::__vec_grow_sel_unk<MapModelCache_unk*>::__alloc_split_unk(list, buf, 1);
    AppendModel_unk(buf, model, index);
    buf.__push_front_unk(list.mData, list.mData + list.mSize);
    list.mSize = 0;
    std::__vec_swap_unk(list.mCap, buf.mCap);
    std::__vec_swap_unk(list.mData, buf.mData);
    list.mSize = buf.mSize;
    buf.mSize = 0;
}
static inline void PushSlow_unk(std::vector<MapModelCache_unk*>& list, unsigned int n, MapModelCache_unk* const& model,
                                unsigned int& index) {
    unsigned int cap = list.mCap;
    if (n < cap) {
        list.__push_fast_unk(n, model);
        return;
    }
    list.__expand_by_cap_unk(1, cap);
    GrowModels_unk(list, model, index);
}
static inline void PushModel_unk(std::vector<MapModelCache_unk*>& list, MapModelCache_unk* const& model,
                                 unsigned int& index) {
    unsigned int n = list.size();
    PushSlow_unk(list, n, model, index);
}

extern "C" MapModelCache_unk* fn_8009F788(const char* path) {
    std::basic_string<char> name = fn_8006B174(std::basic_string<char>(path));
    unsigned int hash = fn_800DC6B4(name.c_str());
    for (MapModelCache_unk** it = GetMapModels_unk().begin(); it != GetMapModels_unk().end(); it++) {
        if (*it != 0 && hash == (*it)->m224) {
            return *it;
        }
    }
    MapModelCache_unk* model = new ((MemoryTag)6, "", "", 0) MapModelCache_unk(path);
    int found = 0;
    for (MapModelCache_unk** it = GetMapModels_unk().begin(); it != GetMapModels_unk().end(); it++) {
        if (*it == 0) {
            *it = model;
            found = 1;
            break;
        }
    }
    if (!found) {
        unsigned int index;
        PushModel_unk(GetMapModels_unk(), model, index);
    }
    return model;
}

// inferred: the model through a const& alias of the slot (the original reloads it after the delete test;
// regperm, mixto4-20261213)
extern "C" void fn_8009FE24() {
    for (MapModelCache_unk** it = GetMapModels_unk().begin(); it != GetMapModels_unk().end(); it++) {
        MapModelCache_unk* const& m = *it;
        if (m != 0 && m->m228 == 0) {
            delete m;
            *it = 0;
        } else if (m != 0) {
            if ((*it)->fn_8009FFCC() == 0 && (*it)->mModel.m20C_0) {
                (*it)->mModel.GetModel_unk()->fn_80095CD0();
            }
        }
    }
}

int MapModelCache_unk::fn_8009FFCC() {
    if (this->m08 == 0) {
        if (this->mFile.fn_80473F50()) {
            return 1;
        }
        fn_800A005C();
        this->mFile.fn_80473F88();
        this->m08 = 1;
    }
    if (this->m0C == 0) {
        if (this->mModel.GetModel_unk()->fn_8008B140()) {
            return 1;
        }
        this->m0C = 1;
    }
    return 0;
}

// inferred: the csv field is read into a local before each sprintf (the original reads it before c_str())
void MapModelCache_unk::fn_800A005C() {
    atn::CsvTab csv((const char*)this->mFile.fn_80470580(), this->mFile.fn_8047059C());
    csv.fn_8005BCE8(atn::lbl_8087D710);
    std::basic_string<char> folder = fn_8006B0C8(std::basic_string<char>(this->mFile.fn_80473F18()));
    float scale = 0.6f;
    do {
        const char* key = csv.fn_8005B9CC();
        if (strcmp(key, "FOLDER") == 0) {
            folder = csv.fn_8005B9CC();
        } else if (strcmp(key, "MODEL") == 0) {
            char path[0x100];
            const char* name = csv.fn_8005B9CC();
            sprintf(path, "%s/%s", folder.c_str(), name);
            const char* node = csv.fn_8005B9CC();
            if (strcmp(node, "") == 0) {
                (this->mModel.GetModel_unk())->fn_8008AD4C(path, 0);
            } else {
                char nodePath[0x100];
                sprintf(nodePath, "%s/%s", folder.c_str(), node);
                (this->mModel.GetModel_unk())->fn_8008AD4C(path, nodePath);
            }
        } else if (strcmp(key, "MODEL_LOD") == 0) {
            char path[0x100];
            const char* name = csv.fn_8005B9CC();
            sprintf(path, "%s/%s", folder.c_str(), name);
            char nodePath[0x100];
            const char* node = csv.fn_8005B9CC();
            sprintf(nodePath, "%s/%s", folder.c_str(), node);
            (this->mModel.GetModel_unk())->fn_80092F1C(path, nodePath, scale * fn_800DC288(csv.fn_8005B9CC()));
        }
    } while (csv.fn_8005BBF8() != 0);
}

namespace atn {

// inferred: inline; its only copy is the one inlined in the constructor of MotionSlot_unk below
// (0x800A03A0 stores the vtable of LH_Motion, but the arrays of slots are destroyed with the
// destructor of MotionSlot_unk 0x800970CC, not the virtual one of LH_Motion 0x80097128)
inline LH_Motion::LH_Motion() {
    m08 = 0;
}

MotionSlot_unk::MotionSlot_unk() {}

void LH_Motion::fn_800A03E4(const char* path) {
    if (m08 != 0) {
        fn_80473F88();
        m08 = 0;
    }
    vf0C(path);
}

int LH_Motion::fn_800A0448() {
    if (fn_80473F50()) {
        return 1;
    }
    if (m08 == 0) {
        m08 = fn_80476884();
    }
    return 0;
}

} // namespace atn


// NONMATCHING: 90.45% - order of the track/key increments and scheduling of the stores

int atn::LH_Motion::fn_800A04A0(MotionPose_unk* pose, const char* name, short* keys, float frame) {
    unsigned int hash = fn_800DC6B4(name);
    MotionData_unk* data = (MotionData_unk*)this->m08;
    for (int i = 0; i < data->m14; i++) {
        MotionNode_unk* node = data->m18[i];
        if (node->m14 == hash) {
            fn_800A0610(pose, node, keys, frame);
            return 1;
        }
    }
    return 0;
}

int atn::LH_Motion::fn_800A0548(MotionPose_unk* pose, unsigned int hash, short* keys, float frame) {
    MotionData_unk* data = (MotionData_unk*)this->m08;
    for (int i = 0; i < data->m14; i++) {
        MotionNode_unk* node = data->m18[i];
        if (node->m14 == hash) {
            fn_800A0610(pose, node, keys, frame);
            return 1;
        }
    }
    return 0;
}

// inferred: the original calls it out of line from fn_800A09D0; the empty release asserts keep it
// over the autoinline threshold
int atn::LH_Motion::fn_800A05AC(unsigned int hash, int start) const {
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    ((void)0);
    if (this->m08 != 0) {
        for (int i = start; i < ((MotionData_unk*)this->m08)->m14; i++) {
            MotionNode_unk* node = ((MotionData_unk*)this->m08)->m18[i];
            if (node->m14 == hash) {
                return i;
            }
        }
    }
    return -1;
}

void atn::LH_Motion::fn_800A05FC(MotionPose_unk* pose, int index, short* keys, float frame) {
    fn_800A0610(pose, ((MotionData_unk*)this->m08)->m18[index], keys, frame);
}

// inferred: quaternion from euler angles (inline copy of atn::Quaternion_unk::fn_801498F0)
static inline atn::Quaternion_unk EulerToQuat_unk(const atn::Vector3& rot) {
    atn::Quaternion_unk q;
    float rx = rot.x;
    float ry = rot.y;
    float rz = rot.z;
    float cx, cy, cz;
    float sx, sy, sz;
    nw4r::math::SinCosRad(&sx, &cx, rx / 2.0f);
    nw4r::math::SinCosRad(&sy, &cy, ry / 2.0f);
    nw4r::math::SinCosRad(&sz, &cz, rz / 2.0f);
    float cycz = cy * cz;
    float sysz = sy * sz;
    q.w = cx * cycz + sx * sysz;
    q.x = sx * cycz - cx * sysz;
    q.y = cz * (cx * sy) + sz * (sx * cy);
    q.z = sz * (cx * cy) - cz * (sx * sy);
    return q;
}

void atn::LH_Motion::fn_800A0610(MotionPose_unk* pose, const MotionNode_unk* node, const short* keys, float frame) {
    int track = 0;
    int key = 0;
    if (node->m18 & 4) {
        pose->mScale.x = node->m1C[track++].fn_8047202C(keys[key++], frame);
        pose->mScale.y = node->m1C[track++].fn_8047202C(keys[key++], frame);
        pose->mScale.z = node->m1C[track++].fn_8047202C(keys[key++], frame);
    }
    if (node->m18 & 2) {
        atn::Vector3 rot;
        rot.x = node->m1C[track++].fn_8047202C(keys[key++], frame);
        rot.y = node->m1C[track++].fn_8047202C(keys[key++], frame);
        rot.z = node->m1C[track++].fn_8047202C(keys[key++], frame);
        pose->m10 = EulerToQuat_unk(rot);
    }
    if (node->m18 & 1) {
        pose->mPos.x = node->m1C[track++].fn_8047202C(keys[key++], frame);
        pose->mPos.y = node->m1C[track++].fn_8047202C(keys[key++], frame);
        pose->mPos.z = node->m1C[track++].fn_8047202C(keys[key++], frame);
    }
    pose->m00 |= node->m18;
}

float atn::LH_Motion::fn_800A08D4() {
    return ((MotionData_unk*)this->m08)->m10;
}

MotionPose_unk::MotionPose_unk() {
    m00 = 0;
    mPos.x = 0.0f;
    mPos.y = 0.0f;
    mPos.z = 0.0f;
    m10.x = 0.0f;
    m10.y = 0.0f;
    m10.z = 0.0f;
    m10.w = 0.0f;
    mScale.x = 1.0f;
    mScale.y = 1.0f;
    mScale.z = 1.0f;
}

// inferred: nonzero while one of the effects or efp files is loading
int atn::MotionCommandData::fn_800A091C() {
    for (unsigned int i = 0; i < mEffects.mSize; i++) {
        if (mEffects[i].IsLoading()) {
            return 1;
        }
    }
    for (unsigned int i = 0; i < mEfps.mSize; i++) {
        if (mEfps[i].IsLoading()) {
            return 1;
        }
    }
    return 0;
}



// inferred: index of each node of a model in a motion (-1: not animated)
extern "C" void fn_800A09D0(short* out, atn::Model* model, atn::LH_Motion* motion) {
    MotionModelRes_unk* res = (MotionModelRes_unk*)model->GetRes_unk();
    MotionModelRes_unk::Node_unk* node;
    int n = res->m44;
    node = res->m4C;
    int start = 0;
    for (int i = 0; i < n; node++, i++) {
        int index = node->m00;
        if (motion->m08 != 0) {
            int found = motion->fn_800A05AC(node->m04, start);
            out[index] = found;
            if (found != -1) {
                start = found;
            }
        } else {
            out[index] = -1;
        }
    }
}

// inferred: explicit instantiation: the string of reserve() goes before the ones of do_replace() in the pool
template void std::basic_string<char>::reserve(std::basic_string<char>::size_type);
