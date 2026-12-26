#include "math/VecAssign_unk.h"
#include "atn/RenderSetting_unk.h"
#include "game/CharaFaceControl.h"
#include "game/CharaTask.h"
#include "atn/Csv.h"
#include "atn/LH_Motion.h"
#include "atn/Memory.h"
#include "atn/Model_unk.h"
#include "std/vector.h"
#include <boost/bind.hpp>
#include "nw4r/math/triangular.h"

extern "C" int strcmp(const char* a, const char* b);
extern "C" float fn_800DC288(const char* s);        // inferred: string to float
extern "C" unsigned int fn_800DC6B4(const char* s); // inferred: string hash
extern "C" int fn_802180A8(const char* name);       // inferred: motion id from its name
extern "C" char lbl_8087D710[2]; // inferred: field separators of the tab CSV
// inferred: reads a node edit from a "NODE_EDIT" line (as in game/EquipItemData.cpp)
extern "C" void fn_80089EE4(Event::PoseKey_unk* edit, atn::CsvTab* csv);
// inferred: node pose helpers of the engine (names unknown)
extern "C" void fn_80099010(void* pose, atn::Model::NodeRes_unk* node);   // inferred: resets a pose
extern "C" void fn_80098948(void* dst, int arg, void* a, void* b, float t); // inferred: blends two poses
// inferred: pose of the node `hash` of a motion at `frame`; zero on success
extern "C" atn::RenderConfig* lbl_8087EFA8;

#include "atn/MotionBuffer.h"


CharaFaceControl::CharaFaceControl() : m00(0), m5C(0), m60(-1.0f), m78(0), m7C(1.0f) {}

// inferred: the original copies the callback and swaps it into the model (the frame and the swap
// temporaries only match this way: perhaps an inline setter of atn::Model taking the function by
// reference)
void CharaFaceControl::Initialize(atn::Model* model) {
    m00 = model;
    boost::function<void(atn::MotionBuffer*, int)> callback(boost::bind(&CharaFaceControl::fn_8011D844, this, _1, _2));
    atn::Model* target = m00;
    boost::function<void(atn::MotionBuffer*, int)> copy(callback);
    copy.swap(target->m370);
}

// inferred: same as Quaternion_unk::fn_801498F0 (game/CharaTask.cpp)
static inline atn::Quaternion_unk ToQuat_unk(const atn::Vector3& rot) {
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

// inferred: names invented; small helpers of fn_8011D844 (blend of a key, scale and turn of a pose, active test)
static inline atn::Vector3 LerpV_unk(const atn::Vector3& a, const atn::Vector3& b, float t) {
    return (b - a) * t + a;
}
static inline void RotateBy_unk(atn::Quaternion_unk& q, const atn::Vector3& rad) {
    atn::Quaternion_unk result;
    atn::Quaternion_unk rot = ToQuat_unk(rad);
    PSQUATMultiply(&q, &rot, &result);
    q = result;
}
static inline void ScaleBy_unk(atn::Vector3& v, const atn::Vector3& s) {
    v.x *= s.x;
    v.y *= s.y;
    v.z *= s.z;
}
static inline float FrameStep_unk() {
    return lbl_8087EFA8->m3A4;
}
static inline bool HasKeys_unk(const CharaFaceControl::MotionSet* s) {
    return s->mKeys.mSize != 0;
}
static inline bool IsOn_unk(const CharaFaceControl::MotionSet* s) {
    return HasKeys_unk(s) && s->m1C;
}
static inline void SetPos_unk(Event::PoseKey_unk& e, const atn::Vector3& v) {
    e.m08 = v;
}
static inline void SetRot_unk(Event::PoseKey_unk& e, const atn::Vector3& v) {
    e.m14 = v;
}
static inline void SetScale_unk(Event::PoseKey_unk& e, const atn::Vector3& v) {
    e.m20 = v;
}
void CharaFaceControl::fn_8011D844(atn::MotionBuffer* nodes, int arg) {
    fn_8011E200(&m04[!m5C], &m44[!m5C], -1.0f);
    fn_8011E200(&m04[m5C], &m44[m5C], -1.0f);
    if (IsOn_unk(&m04[!m5C]) && atn::Abs_unk(m04[m5C].m08 - 1.0f) < 1.1920929e-7f) {
        m04[!m5C].m1C = 0;
    }
    if (m60 >= 0.0f) {
        float weight;
        if (m60 <= m64) {
            weight = m70 * (m60 / m64);
        } else {
            weight = m70 * ((m6C - m60) / m68);
        }
        if (m78 && m60 <= m6C - m68 && m60 >= m64) {
            weight = m70;
        }
        if (weight > 0.0001f) {
            fn_8011E200(&m04[m5C], &m44[m5C], weight);
        }
        m60 -= FrameStep_unk();
    }
    if (m44[!m5C].mSize != 0 || m44[m5C].mSize != 0) {
        atn::Model::Res_unk* res = m00->GetRes_unk();
        atn::MotionBuffer* pose;
        FixedArray_unk<Event::PoseKey_unk, 32> edits;
        edits.mSize = 0;
        for (unsigned int i = 0; i < m44[!m5C].mSize; i++) {
            Event::PoseKey_unk edit = m44[!m5C][i];
            edit.m08 *= m04[!m5C].m08;
            edit.m14 *= m04[!m5C].m08;
            edit.m20 = LerpV_unk(atn::Vector3(1.0f, 1.0f, 1.0f), edit.m20, m04[!m5C].m08);
            edits.PushBack_unk(edit);
        }
        for (unsigned int i = 0; i < m44[m5C].mSize; i++) {
            Event::PoseKey_unk edit = m44[m5C][i];
            bool found = false;
            for (unsigned int j = 0; j < edits.mSize; j++) {
                if (edits.begin()[j].m00 == m44[m5C][i].m00) {
                    SetPos_unk(edit, LerpV_unk(edits[j].m08, edit.m08, m04[m5C].m08));
                    SetRot_unk(edit, LerpV_unk(edits[j].m14, edit.m14, m04[m5C].m08));
                    SetScale_unk(edit, LerpV_unk(edits[j].m20, edit.m20, m04[m5C].m08));
                    edits[j] = edit;
                    found = true;
                    break;
                }
            }
            if (!found) {
                edit.m08 *= m04[m5C].m08;
                edit.m14 *= m04[m5C].m08;
                edit.m20 = LerpV_unk(atn::Vector3(1.0f, 1.0f, 1.0f), edit.m20, m04[m5C].m08);
                edits.PushBack_unk(edit);
            }
        }
        for (int i = 0; i < res->m44; i++) {
            atn::Model::NodeRes_unk* node = res->m48[i];
            int index = node->m18;
            for (unsigned int j = 0; j < edits.mSize; j++) {
                if (node->m14 == edits.begin()[j].m00) {
                    pose = &nodes[index];
                    pose->m00 = 0;
                    fn_80099010(pose, node);
                    pose->m04 += edits[j].m08;
                    RotateBy_unk(pose->m10, edits[j].m14);
                    ScaleBy_unk(nodes[index].m20, edits[j].m20);
                    break;
                }
            }
        }
    }
}

#define FACE_MAX(a, b) ((a) > (b) ? (a) : (b))
#define FACE_MIN(a, b) ((a) < (b) ? (a) : (b))

// inferred: poses of the nodes of a model (name invented)
static inline atn::Model::Node_unk* NodePoses_unk(atn::Model* model) {
    atn::Model::Node_unk* poses = model->m21C.mData;
    return poses;
}

// inferred: the source pose of fn_80098948 goes through a MotionPose_unk* (the original computes the address of the pose
// again after fn_800A0548, 0x8011E628/0x8011E64C)
void CharaFaceControl::fn_8011E200(MotionSet* entry, atn::SimpleVector<Event::PoseKey_unk>* edits,
                                   float weight) {
    // inferred: work buffer of fn_800A0548 (0x12 bytes are cleared before each call), local to the function: in .bss it
    // goes behind the static of the boost::function of Initialize (0x807C7AF0)
    static short work[0xC];
    if (!entry->IsActive_unk()) {
        return;
    }
    bool fixed = weight >= 0.0f;
    if (!fixed) {
        entry->m08 = FACE_MAX(0.0f, FACE_MIN(entry->m10, entry->m08 + entry->m0C));
    }
    atn::Model::Node_unk* poses = NodePoses_unk(m00);
    MotionPose_unk pose;
    atn::Model::Res_unk* res = m00->GetRes_unk();
    unsigned int head = fn_800DC6B4("head");
    unsigned int neck = fn_800DC6B4("neck");
    unsigned int eyeL = fn_800DC6B4("eye_L");
    unsigned int eyeR = fn_800DC6B4("eye_R");
    unsigned int eyelibL = fn_800DC6B4("eyelib_L");
    unsigned int eyelibR = fn_800DC6B4("eyelib_R");
    unsigned int lowerEyelibL = fn_800DC6B4("lowereyelib_L");
    unsigned int lowerEyelibR = fn_800DC6B4("lowereyelib_R");
    unsigned int hairB = fn_800DC6B4("hair_b");
    unsigned int hairB1 = fn_800DC6B4("hair_b1");
    unsigned int hairB2 = fn_800DC6B4("hair_b2");
    unsigned int hairBLong = fn_800DC6B4("hair_b_long");
    unsigned int hairF = fn_800DC6B4("hair_f");
    unsigned int hairF1 = fn_800DC6B4("hair_f1");
    unsigned int hairL = fn_800DC6B4("hair_l");
    unsigned int hairLEnd = fn_800DC6B4("hair_l_end");
    unsigned int hairR = fn_800DC6B4("hair_r");
    unsigned int hairREnd = fn_800DC6B4("hair_r_end");
    for (unsigned int i = 0; i < entry->mKeys.mSize; i++) {
        MotionPart* key = &entry->mKeys[i];
        atn::LH_Motion* motion = m00->fn_80097D40(key->m00 + fixed);
        if (motion == 0) {
            continue;
        }
        float w;
        if (weight > 0.0f) {
            w = weight * key->m04;
        } else {
            w = entry->m08 * key->m04;
        }
        bool full = atn::Abs_unk(w - 1.0f) < 1.1920929e-7f && m7C >= 0.999f;
        for (int j = 0; j < res->m44; j++) {
            atn::Model::NodeRes_unk* node = res->m48[j];
            int index = node->m18;
            if (weight > 0.0f && !(node->m14 == eyelibL || node->m14 == eyelibR || node->m14 == lowerEyelibL ||
                                   node->m14 == lowerEyelibR)) {
                continue;
            }
            if (!entry->m1D && (node->m14 == eyeL || node->m14 == eyeR)) {
                continue;
            }
            if (!entry->m1E && (node->m14 == neck || node->m14 == head)) {
                continue;
            }
            if (!entry->m1F &&
                (node->m14 == hairB || node->m14 == hairB1 || node->m14 == hairB2 || node->m14 == hairBLong ||
                 node->m14 == hairF || node->m14 == hairF1 || node->m14 == hairL || node->m14 == hairLEnd ||
                 node->m14 == hairR || node->m14 == hairREnd)) {
                continue;
            }
            if (key->m08.mSize != 0) {
                bool found = false;
                for (unsigned int k = 0; k < key->m08.mSize; k++) {
                    if (node->m14 == key->m08.mData[k]) {
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    continue;
                }
            }
            memset(work, 0, 0x12);
            pose.m00 = 0;
            if (full) {
                if (motion->fn_800A0548(&poses[index], node->m14, work, entry->m00) == 0 &&
                    (node->m14 == neck || node->m14 == head)) {
                    fn_80099010(&poses[index], node);
                    fn_80099010(&pose, node);
                    fn_80098948(&poses[index], 1, &((MotionPose_unk*)poses)[index], &pose, w);
                }
            } else {
                float w2 = (node->m14 == neck || node->m14 == head) ? w * m7C : w;
                if (motion->fn_800A0548(&pose, node->m14, work, entry->m00) != 0) {
                    fn_80099010(&poses[index], node);
                    fn_80099010(&pose, node);
                    fn_80098948(&poses[index], 1, &((MotionPose_unk*)poses)[index], &pose, w2);
                } else if (node->m14 == neck || node->m14 == head) {
                    fn_80099010(&poses[index], node);
                    fn_80099010(&pose, node);
                    fn_80098948(&poses[index], 1, &((MotionPose_unk*)poses)[index], &pose, w2);
                }
            }
        }
    }
    if (!fixed) {
        entry->m00 += entry->m04;
    }
    if (entry->m08 <= 0.0f) {
        entry->m1C = 0;
    }
}

void CharaFaceControl::SetMotion(int motion, bool eyes, bool head, bool hair,
                                   float speed, float weight) {
    if (m04[m5C].IsActive_unk()) {
        if (motion == m04[m5C].mKeys.mData[0].m00) {
            return;
        }
        m04[m5C].m0C = 0.0f;
        m5C = !m5C;
    }
    MotionPart key(motion);
    m04[m5C].mKeys.Resize_unk(1, 1);
    m04[m5C].mKeys.mData[0] = key;
    m04[m5C].m00 = 0.0f;
    m04[m5C].m04 = 1.0f;
    m04[m5C].m08 = weight;
    m04[m5C].m0C = 0.1f;
    m04[m5C].m10 = speed;
    m04[m5C].m1C = 1;
    m04[m5C].m1D = eyes;
    m04[m5C].m1E = head;
    m04[m5C].m1F = hair;
    m44[m5C].clear();
}

// inferred: copy of the keys of a motion, element by element through inlines (names invented)
static inline int NodeCount_unk(const atn::SimpleArray<int>& nodes) {
    return nodes.mSize;
}
static inline void ResizeNodes_unk(atn::SimpleArray<int>& nodes, int n) {
    nodes.Resize_unk(n, 0);
}
static inline void CopyNodes_unk(atn::SimpleArray<int>& dst, const atn::SimpleArray<int>& src) {
    for (unsigned int i = 0; i < dst.mSize; i++) {
        dst.mData[i] = src[i];
    }
}
static inline void CopyKey_unk(CharaFaceControl::MotionPart& dst, const CharaFaceControl::MotionPart& src) {
    dst.m00 = src.m00;
    dst.m04 = src.m04;
    ResizeNodes_unk(dst.m08, NodeCount_unk(src.m08));
    CopyNodes_unk(dst.m08, src.m08);
}
static inline void SetKeys_unk(atn::SimpleArray<CharaFaceControl::MotionPart>& dst,
                               const atn::SimpleArray<CharaFaceControl::MotionPart>& src) {
    dst.Resize_unk(src.mSize, 0);
    for (unsigned int i = 0; i < dst.mSize; i++) {
        CopyKey_unk(dst.mData[i], src[i]);
    }
}
void CharaFaceControl::SetMotionParts(const atn::SimpleArray<MotionPart>& keys, bool eyes, bool head,
                                   float speed, float weight) {
    if (m04[m5C].IsActive_unk()) {
        if (m04[m5C].mKeys[0].m00 == keys[0].m00) {
            return;
        }
        m04[m5C].m0C = 0.0f;
        m5C = !m5C;
    }
    SetKeys_unk(m04[m5C].mKeys, keys);
    m04[m5C].m00 = 0.0f;
    m04[m5C].m04 = 1.0f;
    m04[m5C].m08 = weight;
    m04[m5C].m0C = 0.1f;
    m04[m5C].m10 = speed;
    m04[m5C].m1C = 1;
    m04[m5C].m1D = eyes;
    m04[m5C].m1E = head;
    m44[m5C].clear();
}

void CharaFaceControl::ClearMotion(bool fade) {
    if (fade != 0) {
        if (m04[m5C].IsActive_unk()) {
            m04[m5C].m0C = -0.1f;
        }
    } else {
        m04[!m5C].m1C = 0;
        m04[m5C].m1C = 0;
    }
}

void CharaFaceControl::StartBlink(float weight, float m74_, float total, float fadeOut, float fadeIn) {
    m70 = weight;
    m74 = m74_;
    m64 = fadeIn;
    m68 = fadeOut;
    if ((float)__fabs(total) < 1.1920929e-7f) {
        m6C = m64 + m68;
    } else {
        m6C = total;
    }
    m60 = m6C;
}

void FaceData_unk::fn_8011EEA0(const char* path) {
    mKeys.Free_unk();
    GetHandle_unk()->vf0C(path);
}

// inferred: list of node hashes; its destructor tests `this` three times (one level more than a plain
// std::vector, as IntList_unk of db/ArrowSet_unk)
struct HashList_unk : public std::vector<int> {};

int FaceData_unk::fn_8011EF14() {
    if (mKeys.mSize == 0) {
        if (mLoader.fn_80473F50() != 0) {
            return 1;
        }
        int size = mLoader.fn_8047059C();
        atn::CsvTab csv((const char*)mLoader.fn_80470580(), size);
        csv.fn_8005BCE8(lbl_8087D710);
        int motions = 0;
        int edits = 0;
        do {
            const char* field = csv.fn_8005B9CC();
            if (field[0] != '\0' && field[0] != ';') {
                if (strcmp(field, "MOTION") == 0) {
                    motions++;
                } else if (strcmp(field, "NODE_EDIT") == 0) {
                    edits++;
                }
            }
        } while (csv.fn_8005BBF8() != 0);
        if (motions > 0) {
            mKeys.Resize_unk(motions, 1);
        }
        if (edits > 0) {
            mEdits.Resize_unk(edits);
        }
        int key = 0;
        int edit = 0;
        csv.Reset_unk();
        do {
            const char* field = csv.fn_8005B9CC();
            if (field[0] == '\0' || field[0] == ';') {
                continue;
            }
            if (strcmp(field, "MOTION") == 0) {
                CharaFaceControl::MotionPart* k = &mKeys[key++];
                k->m00 = fn_802180A8(csv.fn_8005B9CC());
                if (k->m00 < 0) {
                    continue;
                }
                k->m04 = fn_800DC288(csv.fn_8005B9CC());
                HashList_unk nodes;
                for (;;) {
                    if (*csv.fn_8005B9CC() == '\0') {
                        break;
                    }
                    nodes.push_back(fn_800DC6B4(field));
                }
                if (nodes.size() != 0) {
                    k->m08.Resize_unk(nodes.size(), 1);
                    for (unsigned int i = 0; i < nodes.size(); i++) {
                        k->m08.mData[i] = nodes[i];
                    }
                }
            } else if (strcmp(field, "NODE_EDIT") == 0) {
                fn_80089EE4(&mEdits.mData[edit++], &csv);
            }
        } while (csv.fn_8005BBF8() != 0);
        mLoader.fn_80473F88();
    }
    return 0;
}
