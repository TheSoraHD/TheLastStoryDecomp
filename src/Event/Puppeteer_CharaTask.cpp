// Event/Puppeteer_CharaTask.cpp (0x8000CBD0-0x800142C4): Event::Puppeteer<CharaTask>, Event::Puppeteer<atn::Model>
// and Event::Actor, the actors of an event sequence.
#include "std/vector.h"
#include "atn/ColorF_unk.h"

// inferred: the material colors saved by an actor (m158 and m170 of Event::Actor). Not used by name: it completes
// std::vector<ColorF_unk> before std::vector<int> (game/IntVector_unk.h, read by Event/Actor.h), and the "Memory allocation
// failure" strings come out in reverse order: 0x80775A88 (words), 0x80775AA4 (ColorF_unk), 0x80775AC0 (string). Name
// invented.
struct ActorColors_unk {
    std::vector<ColorF_unk> mColors;
};
#include "Event/Puppeteer.h"
#include "math/VecAssign_unk.h"
#include "Event/Actor.h"
#include "Event/Sequence.h"
#include "game/CharaTask.h"
#include "game/GimmickCommon.h"
#include "atn/Model_unk.h"
#include "atn/ModelPose_unk.h"
#include "Event/Manager.h"
#include "game/PlayerManager.h"
#include "game/NpcManager.h"
#include "game/NpcTask.h"
#include "game/FriendManager.h"
#include "game/EnemyManager.h"
#include "game/EnemyTask.h"
#include "game/GimmickManager.h"
#include "game/GameScene.h"
#include "game/GameTask.h"
#include "Event/Action.h"
#include "chr/CharaEquip_unk.h"
#include "atn/PBone.h"
#include "std/string_members.h"
#include "atn/DebugMessages_unk.h"

// inferred: never called (the linker removes it): its direct uses make reserve and do_replace come out behind ~basic_string and in
// front of ~__vec_split_unk<int> (0x80013D60-0x800142C4). Name invented.
void AppendName_unk(std::string& s, const char* p) {
    s.reserve(16);
    s.replace(0, 1, p, p + 1);
}
extern "C" GameTask* lbl_8087F430; // inferred: the field

extern "C" void* memset(void* dst, int c, unsigned long n);
extern "C" int sprintf(char* s, const char* format, ...);
extern "C" int atoi(const char* s);
extern "C" unsigned int fn_800DC6B4(const char* s); // inferred: string hash
extern "C" void fn_800D2338(atn::Task* task);       // inferred: removes the task
extern "C" PlayerManager* lbl_8087F8A0;             // inferred: the party manager
// inferred: motion resource info (as in game/CharaTask.cpp: fn_802096A8 looks it up by the motion name)
#include "db/CharaMotionParam_unk.h"

// inferred: the party manager and the event manager (weak copies 0x8000D9E8 and 0x8000DB1C; their names are
// unknown, other files call them as fn_8000D9E8 and fn_8000DB1C)
extern "C" inline PlayerManager* fn_8000D9E8() {
    return lbl_8087F8A0;
}
inline PlayerTask* PlayerManager::GetLeader_unk() {
    return m54;
}
inline PlayerTask* PlayerManager::GetHead_unk() {
    return mHead;
}
inline int CharaTask::GetCharaNo_unk() {
    return m50;
}
inline void CharaTask::SetM58_unk(int v) {
    m58 = v;
}
inline Event::Sequence* Event::Actor::GetSequence_unk() const {
    return m04;
}
extern "C" inline Event::Manager* fn_8000DB1C() {
    return lbl_8087F540;
}

namespace Event {
// inferred: as in Event/ActionActorPosition.cpp (inlined in Event::Actor::fn_8000E6B0 and fn_8000E7B8)
template <class T>
T* DataList_unk<T>::Find_unk(int id) {
    for (int i = 0; i < (int)this->size(); i++) {
        T* p = &(*this)[i];
        if (id == p->m14) {
            return p;
        }
    }
    return 0;
}
} // namespace Event

// inferred: loaded data of the first level of the model (weak copy 0x8000DD04)
// The empty asserts put the callers that keep it out of line over the inline budget, as in the
// original (Event::Actor::fn_8000DB24 and fn_8000E474 call all their inlines).
inline atn::Model::Res_unk* atn::Model::fn_8000DD04() {
    SEQ_ASSERT100_UNK;
    SEQ_ASSERT100_UNK;
    SEQ_ASSERT100_UNK;
    SEQ_ASSERT100_UNK;
    SEQ_ASSERT100_UNK;
    SEQ_ASSERT100_UNK;
    SEQ_ASSERT100_UNK;
    SEQ_ASSERT100_UNK;
    SEQ_ASSERT100_UNK;
    SEQ_ASSERT100_UNK;
    SEQ_ASSERT100_UNK;
    SEQ_ASSERT100_UNK;
    return GetRes_unk();
}

namespace Event {
// inferred: largest of three values (std::max by reference)
inline float MaxScale_unk(const float& a, const float& b) {
    return (a > b) ? a : b;
}

// inferred: column of a matrix (inlined; name invented)
inline atn::Vector3 MtxCol_unk(const atn::Matrix3x4& m, int i) {
    return atn::Vector3(m.m[0][i], m.m[1][i], m.m[2][i]);
}

// inferred: sets the world matrix of a model and its largest scale axis (inlined; name invented)
static inline void SetModelMtx_unk(atn::Model* model, const atn::Matrix3x4& m) {
    static_cast<atn::Matrix3x4&>(model->mMtx) = m;
    float sz = MtxCol_unk(m, 2).Length_unk();
    float sy = MtxCol_unk(m, 1).Length_unk();
    float sx = MtxCol_unk(m, 0).Length_unk();
    atn::Vector3 scale(sx, sy, sz);
    // inferred: a max macro (the inner max is evaluated again for the result)
    model->m54 = scale.x > MaxScale_unk(scale.y, scale.z) ? scale.x : MaxScale_unk(scale.y, scale.z);
}




template <>
int Puppeteer<CharaTask>::vf0C() {
    return 1;
}

// inferred: states 11 and 12 of a sequence (inlined; name invented)
inline bool IsPlayState_unk(int state) {
    bool r = true;
    if (state != 11 && state != 12) {
        r = false;
    }
    return r;
}

// inferred: rotation matrix from angles, applied in the order y, x, z (as MakeRotYXZ_unk of ActionActorPosition)
static inline atn::Matrix3x4 MakeRot_unk(const atn::Vector3& rot) {
    atn::Matrix3x4 r;
    r.SetIdentity();
    if (0.0f != rot.y) {
        atn::Matrix3x4::RotateAxis_unk(r, 'y', rot.y);
    }
    if (0.0f != rot.x) {
        atn::Matrix3x4::RotateAxis_unk(r, 'x', rot.x);
    }
    if (0.0f != rot.z) {
        atn::Matrix3x4::RotateAxis_unk(r, 'z', rot.z);
    }
    return r;
}

// inferred: rotation of the character (name invented)
static inline const atn::Vector3& RotOf_unk(const CharaTask* chara) {
    return chara->mRot;
}

// inferred: a * b by value (name invented)
static inline atn::Matrix3x4 Concat_unk(const atn::Matrix3x4& a, const atn::Matrix3x4& b) {
    atn::Matrix3x4 m;
    PSMTXConcat(a.m, b.m, m.m);
    return m;
}

// inferred: places the character on the matrix m54 while the sequence plays (states 10-12): the matrix the
// character follows (CharaTask::mF1C) is m88 = m54 (with the position of the character unless mB8, the
// rotation of the character unless mB9) * m58
template <>
void Puppeteer<CharaTask>::vf10() {
    if (m50 == 0) {
        return;
    }
    int state = m50->m194;
    if (state != 10 && !IsPlayState_unk(state)) {
        return;
    }
    CharaTask* chara = m48;
    if (chara != 0 && chara->m55C == 8 && chara->IsFlag_unk(4)) {
        atn::Matrix3x4* node = m54;
        if (node != 0) {
            atn::Matrix3x4 mtx(*node);
            if (mB8 == 0) {
                mtx.fn_801479E4(chara->mPos);
                m58.m[0][3] = 0.0f;
                m58.m[1][3] = 0.0f;
                m58.m[2][3] = 0.0f;
            }
            if (mB9 == 0) {
                atn::Vector3 t = mtx.GetTrans_unk();
                mtx = MakeRot_unk(RotOf_unk(m48));
                mtx.fn_801479E4(t);
                atn::VecAssign_unk(t, m58.GetTrans_unk());
                m58 = MakeRot_unk(lbl_807C7030);
                m58.fn_801479E4(t);
            }
            m88 = Concat_unk(mtx, m58);
            m48->mF1C = (int)&m88;
        }
        m48->fn_80145334();
        if (m54 != 0) {
            m48->mF1C = 0;
        }
    }
}

template <>
void Puppeteer<CharaTask>::vf14() {
    if (m50 == 0) {
        return;
    }
    if (m50->m194 != 10) {
        bool ending = m50->m194 == 11 || m50->m194 == 12;
        if (!ending) {
            return;
        }
    }
    CharaTask* chara = m48;
    if (chara != 0 && chara->m55C == 8 && chara->IsFlag_unk(4)) {
        chara->fn_80149A30();
    }
}

template <>
int Puppeteer<atn::Model>::vf0C() {
    return 1;
}

// inferred: places the model on the node matrix m54 (if any) and computes its matrix stack while the
// sequence plays (states 10-12)
template <>
void Puppeteer<atn::Model>::vf10() {
    if (m50 == 0) {
        return;
    }
    int state = m50->m194;
    if (state != 10 && !IsPlayState_unk(state)) {
        return;
    }
    if (m54 != 0) {
        atn::Matrix3x4 m;
        PSMTXConcat(m54->m, GetTarget_unk()->mMtx.m, m.m);
        SetModelMtx_unk(m48, m);
    }
    m48->fn_80097E80(1);
    m48->CalcMatrixStack(atn::ModelNodeCallback_unk());
    m54 = 0;
}

} // namespace Event

// inferred: zero offsets of the render camera (declared in game/GameCamera.h)
inline GameCameraOffset_unk::GameCameraOffset_unk() : mPos(0.0f, 0.0f, 0.0f), mTarget(0.0f, 0.0f, 0.0f), mFovy(0.0f) {}

namespace Event {

template <>
void Puppeteer<atn::Model>::vf14() {
    if (m4C_0 != 1) {
        return;
    }
    if (m50 == 0) {
        return;
    }
    if (m50->m194 != 10) {
        bool ending = m50->m194 == 11 || m50->m194 == 12;
        if (!ending) {
            return;
        }
    }
    m48->fn_8008CD60();
}

Actor::Actor(Sequence* owner, const char* name, int id)
    : CommonData(owner, name, id), m20(0), m58(-1) {
    m1C = 0;
    m18 = 0;
    mB8[0] = 0;
    mB8[1] = 0;
    mB8[2] = 0;
    mC4 = lbl_807C7030;
    mD0 = lbl_807C7030;
    mDC = lbl_807C7030;
    mE8 = lbl_807C7030;
    mF4 = lbl_807C7030;
    m100 = lbl_807C7030;
    m10C = lbl_807C7030;
    m130 = -1;
    m134 = -1;
    m144 = 1;
    m145 = 1;
    m146 = 1;
    m188 = 1;
    m154 = 0;
}

// inferred: character of kind `type` with character id `id` (leader, NPCs, friends and enemies)
extern "C" CharaTask* fn_8000D8C0(int type, int id) {
    if (fn_8000D9E8() != 0) {
        CharaTask* leader = fn_8000D9E8()->GetLeader_unk();
        if (leader != 0 && type == leader->mType && id == leader->GetCharaNo_unk()) {
            return leader;
        }
    }
    if (NpcManager::sInstance != 0) {
        for (NpcTask* c = NpcManager::sInstance->mHead; c != 0; c = c->mNext) {
            if (type == c->mType && id == c->m50) {
                return c;
            }
        }
    }
    if (FriendManager::sInstance != 0) {
        for (PlayerTask* c = (PlayerTask*)FriendManager::sInstance->fn_8036554C(); c != 0; c = c->mNext) {
            if (type == c->mType && id == c->m50) {
                return c;
            }
        }
    }
    if (EnemyManager::sInstance != 0) {
        for (EnemyTask* c = EnemyManager::sInstance->mHead; c != 0; c = c->mNext) {
            if (type == c->mType && id == c->m50) {
                return c;
            }
        }
    }
    return 0;
}

// inferred: character of kind `type` placed on the set point `point` (NPCs, friends and enemies)
extern "C" CharaTask* fn_8000DA00(int type, int point) {
    if (NpcManager::sInstance != 0) {
        for (NpcTask* c = NpcManager::sInstance->mHead; c != 0; c = c->mNext) {
            if (type == c->mType && point == c->m58) {
                return c;
            }
        }
    }
    if (FriendManager::sInstance != 0) {
        for (PlayerTask* c = (PlayerTask*)FriendManager::sInstance->fn_8036554C(); c != 0; c = c->mNext) {
            if (type == c->mType && point == c->m58) {
                return c;
            }
        }
    }
    if (EnemyManager::sInstance != 0) {
        for (EnemyTask* c = EnemyManager::sInstance->mHead; c != 0; c = c->mNext) {
            if (type == c->mType && point == c->m58) {
                return c;
            }
        }
    }
    return 0;
}

// inferred: character id of the set point `point` of the scene (-1 if missing)
extern "C" int fn_8000DAF0(int type, int point) {
    GameScene* scene = lbl_8087F430 != 0 ? lbl_8087F430->m10D8 : fn_8000DB1C()->m1A6C;
    return scene->fn_803CC5E4(type, point);
}

void Actor::fn_8000DB24(Sequence* seq, int kind, int id) {
    int chara = fn_8000DAF0(kind, id);
    if (chara == -1) {
        m20 = 0;
        return;
    }
    m20 = 1;
    m18_6 = 1;
    CharaTask* c = fn_8000DA00(kind, id);
    if (c == 0) {
        CharaTask* head = fn_8000D9E8() != 0 ? fn_8000D9E8()->GetHead_unk() : 0;
        if (head != 0 && chara == head->GetCharaNo_unk()) {
            c = head;
        } else {
            c = fn_8000DB1C()->fn_8047FF70(kind, chara, 0.0f, lbl_807C7030);
            if (c != 0) {
                c->SetM58_unk(id);
            }
        }
    }
    if (c == 0) {
        m20 = 0;
        return;
    }
    m1C = Puppeteer<CharaTask>::Create_unk(seq, c);
    atn::Model::Res_unk* res = ((Puppeteer<CharaTask>*)m1C)->GetTarget_unk()->GetModel_unk()->fn_8000DD04();
    if (res != 0) {
        for (int i = 0; i < res->m30; i++) {
            unsigned int hash = fn_800DC6B4(res->m50[i]);
            ColorF_unk color((((Puppeteer<CharaTask>*)m1C)->GetTarget_unk()->GetModel_unk()->fn_800929C0(hash))->fn_8000DD98());
            m158.push_back(color);
            m170.push_back(color);
            int shown = ((Puppeteer<CharaTask>*)m1C)->GetTarget_unk()->GetModel_unk()->fn_80093E90(hash);
            m164.push_back(shown);
            m17C.push_back(shown);
        }
    }
}

// inferred: instantiated behind their first caller, as in the original (their "vector length error" opens the
// string pool)
} // namespace Event
namespace Event {

void Actor::fn_8000E474(Sequence* seq, int kind, int id) {
    m18_6 = 0;
    m20 = 1;
    CharaTask* c = fn_8000D8C0(kind, id);
    if (c == 0) {
        c = fn_8000DB1C()->fn_8047FF70(kind, id, 0.0f, lbl_807C7030);
    }
    if (c == 0) {
        m20 = 0;
        return;
    }
    m1C = Puppeteer<CharaTask>::Create_unk(seq, c);
    atn::Model::Res_unk* res = ((Puppeteer<CharaTask>*)m1C)->GetTarget_unk()->GetModel_unk()->fn_8000DD04();
    if (res != 0) {
        for (int i = 0; i < res->m30; i++) {
            unsigned int hash = fn_800DC6B4(res->m50[i]);
            ColorF_unk color((((Puppeteer<CharaTask>*)m1C)->GetTarget_unk()->GetModel_unk()->fn_800929C0(hash))->fn_8000DD98());
            m158.push_back(color);
            m170.push_back(color);
            int shown = ((Puppeteer<CharaTask>*)m1C)->GetTarget_unk()->GetModel_unk()->fn_80093E90(hash);
            m164.push_back(shown);
            m17C.push_back(shown);
        }
    }
}

void Actor::fn_8000E5D0(int id, int usbId) {
    if (GimmickManager::instance_ == 0) {
        m20 = 0;
        return;
    }
    m18_6 = 1;
    m20 = 2;
    m1C = 0;
    for (GimmickCommon* g = GimmickManager::instance_->mHead; g != 0; g = g->m5C) {
        if (id == g->mId && usbId == g->m4C) {
            m1C = g;
            break;
        }
    }
    if (m1C == 0) {
        if (lbl_8087EEB8 != 0) {
            char buf[256];
            sprintf(buf, "Gimmick not found! (id=%d, usbId=%d)", id, usbId);
            lbl_8087EEB8->fn_800697D8(buf);
        }
        m20 = 0;
    }
}

void Actor::fn_8000E6B0(Sequence* seq, int id) {
    ModelData* data = seq->mF4.Find_unk(id);
    if (data == 0) {
        m20 = 0;
        return;
    }
    m18_6 = 0;
    m20 = 3;
    atn::Model* model = data->m24;
    m1C = Puppeteer<atn::Model>::Create_unk(seq, model);
}

void Actor::fn_8000E7B8(Sequence* seq, int id) {
    DummyData* data = seq->m104.Find_unk(id);
    if (data == 0) {
        m20 = 0;
        return;
    }
    m18_6 = 0;
    m20 = 4;
    m1C = (atn::Task*)data;
}

void Actor::vf08() {
    Sequence* seq = GetSequence_unk();
    if (m08.size() == 0 || m08 == "!world") {
        m20 = 6;
        return;
    }
    if (m08 == "!player") {
        m20 = 7;
        m1C = Puppeteer<CharaTask>::Create_unk(seq, fn_8000D9E8()->GetLeader_unk());
        atn::Model::Res_unk* res = ((Puppeteer<CharaTask>*)m1C)->GetTarget_unk()->GetModel_unk()->fn_8000DD04();
        if (res != 0) {
            for (int i = 0; i < res->m30; i++) {
                unsigned int hash = fn_800DC6B4(res->m50[i]);
                ColorF_unk color(
                    (((Puppeteer<CharaTask>*)m1C)->GetTarget_unk()->GetModel_unk()->fn_800929C0(hash))->fn_8000DD98());
                m158.push_back(color);
                m170.push_back(color);
                int shown = ((Puppeteer<CharaTask>*)m1C)->GetTarget_unk()->GetModel_unk()->fn_80093E90(hash);
                m164.push_back(shown);
                m17C.push_back(shown);
            }
        }
        return;
    }
    // inferred: "<kind><number>[.<number>]", the kind in two letters
    unsigned short kind = (m08[0] << 8) | m08[1];
    char first[32];
    char second[32];
    memset(first, 0, sizeof(first));
    memset(second, 0, sizeof(second));
    int n = 0;
    char* p = first;
    for (int i = 2; i < (int)m08.size(); i++) {
        if (m08[i] >= '0' && m08[i] <= '9') {
            p[n] = m08[i];
            n++;
        } else if (m08[i] == '.') {
            p[n] = 0;
            p = second;
            n = 0;
        } else if (m08[i] != '_') {
            return;
        }
    }
    p[n] = 0;
    int id = atoi(first);
    int sub = atoi(second);
    switch (kind) {
    case 'em':
        fn_8000DB24(seq, 2, id);
        break;
    case 'fr':
        fn_8000DB24(seq, 3, id);
        break;
    case 'np':
        fn_8000DB24(seq, 1, id);
        break;
    case 'ev':
        fn_8000E474(seq, 4, id);
        break;
    case 'gm':
        fn_8000E5D0(id, sub);
        break;
    case 'md':
        fn_8000E6B0(seq, id);
        break;
    case 'dm':
        fn_8000E7B8(seq, id);
        break;
    }
    mB8[0] = 0;
    mB8[1] = 0;
    mB8[2] = 0;
}

void Actor::vf0C() {
    unsigned int kill = GetSequence_unk()->mNoKill_unk;
    switch (m20) {
    case 7:
    case 1:
        if (kill) {
            for (int i = 0; i < (int)mAC.size(); i++) {
                GetChara_unk()->fn_8014F4FC(mAC[i].m00, mAC[i].m04);
            }
            fn_800D2338(m1C);
            m1C = 0;
        }
        break;
    case 3:
        if (kill) {
            fn_800D2338(m1C);
            m1C = 0;
        }
        break;
    }
    m1C = 0;
    m20 = 0;
}

int Actor::vf10() const {
    if (m20 == 6) {
        return 1;
    }
    if (m1C == 0) {
        return 1;
    }
    switch (m20) {
    case 7:
    case 1:
        if (!((Puppeteer<CharaTask>*)m1C)->m48->IsFlag_unk(2)) {
            return 0;
        }
        if (((Puppeteer<CharaTask>*)m1C)->m48->fn_8014FAD0()) {
            return 0;
        }
        if (((Puppeteer<CharaTask>*)m1C)->m48->mAC != 3) {
            return 0;
        }
        break;
    case 3:
        if (((Puppeteer<atn::Model>*)m1C)->m48->fn_8008B140()) {
            return 0;
        }
        break;
    case 4:
        return 1;
    }
    return 1;
}

// inferred: as in Event/ActionActorPosition.cpp
inline bool Actor::IsState6_unk() const {
    return m20 == 6;
}

// inferred: an equipment part of the list is still loading (inlined; name invented)
inline bool IsEquipLoading_unk(EquipList_unk& list) {
    for (unsigned int i = 0; i < list.size(); i++) {
        if (list[i]->fn_8056405C() != 0) {
            return true;
        }
    }
    return false;
}

// inferred: update of the actor (Event::Sequence::vf10): weights of the motions played together, the
// event flag of the character and the equipment parts waiting to be attached
void Actor::fn_8000EE8C() {
    if (m1C == 0) {
        return;
    }
    if (IsState6_unk()) {
        return;
    }
    if (m18_7 == 1) {
        return;
    }
    CharaTask* chara = fn_800128FC();
    if (chara != 0 && GetSequence_unk()->m194 == 10) {
        int frame = (int)GetSequence_unk()->m198;
        float total = 0.0f;
        int count = 0;
        for (int i = 0; i < 3; i++) {
            if (mB8[i] != 0) {
                total += mB8[i]->fn_8053A2E8(mB8[i]->fn_805393A4(frame));
                count++;
            }
        }
        if (count >= 2) {
            atn::Model* model = fn_8001296C();
            model->m34C = 3;
            for (int i = 0; i < 3; i++) {
                if (mB8[i] == 0) {
                    model->mTracks[i].m20 = 0.0f;
                } else {
                    model->mTracks[i].m20 = mB8[i]->fn_8053A2E8(mB8[i]->fn_805393A4(frame)) / total;
                }
            }
        }
    }
    if (lbl_8087F430 == 0 && chara != 0) {
        if (fn_8000DB1C()->m2384 != 0) {
            if (GetSequence_unk()->m194 == 10) {
                if (!chara->IsFlag54C_unk(0x200000)) {
                    chara->m54C |= 0x200000;
                }
            } else if (chara->IsFlag54C_unk(0x200000)) {
                chara->m54C &= ~0x200000;
            }
        } else if (chara->IsFlag54C_unk(0x200000)) {
            chara->m54C &= ~0x200000;
        }
    }
    // inferred: the list holds equipment parts (chr::CharaEquip_unk*)
    if (m148.size() != 0) {
        if (!IsEquipLoading_unk(m148)) {
            CharaTask* const& owner = GetChara_unk();
            for (unsigned int j = 0; j < m148.size(); j++) {
                owner->fn_80150178(m148[j]->m000, m148[j]);
                m148[j]->fn_80566010();
            }
            m148.clear();
        }
    }
}

// inferred: nonzero to bool (inlined; name invented)
inline bool ToBool_unk(unsigned int v) {
    return v != 0;
}

// inferred: bit 24 of m18 (m18_7), read from the word: the original reloads m18 after the test (inlined;
// name invented)
static inline bool IsNoReset_unk(const unsigned int& flags) {
    return ((flags >> 24) & 1) == 1;
}

// inferred: copies the node edits of a model to an empty list (inlined in fn_8000F1EC). Name invented.
static inline void CopyEdits_unk(atn::SimpleVector<PoseKey_unk>& list, const atn::SimpleVector<PoseKey_unk>& edits) {
    list.Resize_unk(edits.size());
    for (unsigned int i = 0; i < list.mSize; i++) {
        list.mData[i] = edits[i];
    }
}

// inferred: start of the event: saves in m18 and m24 the state of the character that fn_8000FAE8 gives back
// (control mode, task and collision flags, node edits, physics bones) and takes the character over
void Actor::fn_8000F1EC() {
    if (m18_0 == 1) {
        return;
    }
    for (int i = 0; i < 3; i++) {
        mB8[i] = 0;
    }
    mC4 = lbl_807C7030;
    mDC = lbl_807C7030;
    mE8 = lbl_807C7030;
    mF4 = lbl_807C7030;
    m100 = lbl_807C7030;
    switch (m20) {
    case 7:
    case 1: {
        if (IsNoReset_unk(m18)) {
            break;
        }
        m18_8 = GetChara_unk()->m55C;
        if (m18_8 == 6) {
            GetChara_unk()->fn_80178208(0);
        }
        m18_16 = GetChara_unk()->mFlags >> 2;
        m18_17 = GetChara_unk()->mFlags;
        m18_18 = GetChara_unk()->fn_80339F04() != 0;
        m18_19 = !((GetChara_unk()->mFlags >> 2) & 1) && (GetChara_unk()->mColli.mFlags & 1);
        m18_20 = GetChara_unk()->mStatus.mParamB.m9C;
        m18_21 = ToBool_unk(GetChara_unk()->mFlag18);
        m18_22 = ToBool_unk(GetChara_unk()->m1220.m10);
        CharaTask* chara = ((Puppeteer<CharaTask>*)m1C)->m48;
        // inferred: the list is emptied here, with the old data in a local: it takes its register (r7, 0x8000F35C) behind
        // the character (r6, 0x8000F358)
        const atn::SimpleVector<PoseKey_unk>& edits = chara->GetModel_unk()->mD8;
        atn::SimpleVector<PoseKey_unk>& saved = m24.m00;
        saved.mSize = 0;
        saved.mCapacity = 0;
        PoseKey_unk* old = saved.mData;
        if (old != 0) {
            delete[] old;
            saved.mData = 0;
        }
        CopyEdits_unk(saved, edits);
        m24.m0C = GetChara_unk()->m674;
        m24.m10 = GetChara_unk()->mPos;
        m24.m1C = GetChara_unk()->mRot;
        atn::FixedArray_unk<atn::PBoneInterface*, 8>& bones = GetChara_unk()->GetModel_unk()->m384;
        m24.m28.clear();
        for (int i = 0; i < (int)bones.size(); i++) {
            m24.m28.push_back(bones.mData[(unsigned int)i]->vf24());
        }
        GetChara_unk()->fn_8016E970(8);
        GetChara_unk()->mFlags |= 4;
        GetChara_unk()->fn_800D246C(1);
        GetChara_unk()->fn_8016E5F0(1);
        GetChara_unk()->mColli.mFlags |= 1;
        GetChara_unk()->mStatus.mParamB.m9C &= ~1;
        GetChara_unk()->fn_801446F0();
        GetChara_unk()->mLook.fn_80129A48(0.3f);
        GetChara_unk()->m1188.ClearMotion(false);
        if (GetChara_unk()->IsFlag3_unk()) {
            GetChara_unk()->mFlag3 = 0;
        }
        if (GetChara_unk()->IsFlag5_unk()) {
            GetChara_unk()->mFlag5 = 0;
        }
        GetChara_unk()->mFC0 = 0;
        if (GetChara_unk()->mFlag31) {
            GetChara_unk()->fn_801539E0();
            if (GetChara_unk()->mType == 0) {
                m24.m0C = GetChara_unk()->m674;
            }
        }
        if (GetChara_unk()->mFlag6) {
            GetChara_unk()->fn_80155DAC(0);
            if (GetChara_unk()->mType == 0) {
                m24.m0C = GetChara_unk()->m674;
            }
        }
        if (GetChara_unk()->m139C != 0) {
            GetChara_unk()->fn_8017A33C(0, 1);
        }
        GetChara_unk()->fn_80164DCC(0);
        if (GetChara_unk()->m1208 != 0) {
            GetChara_unk()->fn_801750FC();
        }
        CharaTask* c = GetChara_unk();
        if (c->m13FC != 0) {
            c->fn_8017AC44(0);
            c->m13FC->fn_801765D8();
        }
        m58 = -1;
        break;
    }
    case 2:
        m18_16 = m1C->mFlags >> 2;
        m18_17 = m1C->mFlags;
        m18_18 = ((GimmickCommon*)m1C)->m9C != 0;
        break;
    }
    m18_0 = 1;
}

// inferred: sets or clears `bit` of a flag word (inlined; name invented)
inline void SetFlagBit_unk(unsigned int& flags, unsigned int bit, unsigned int on) {
    if (on == 1) {
        flags |= bit;
    } else {
        flags &= ~bit;
    }
}

// inferred: enables or disables the motion commands of the character (inlined; name invented)
static inline void SetMotionCommands_unk(CharaTask* chara, bool on) {
    chara->m1220.m10 = on;
}

// inferred: clears m1154 of the character (inlined; name invented)
static inline void Clear1154_unk(CharaTask* chara) {
    chara->m1154.m00 = 0;
    chara->m1154.m04 = 0.0f;
}

// inferred: height of the point looked at by the camera (inlined; name invented)
static inline void SetCameraOffsetY_unk(float y) {
    GameCameraOffset_unk offset;
    offset.mPos.y = y;
    lbl_8087F430->mCamera.mOffset = offset;
}

// inferred: matrix of the node called `name` (inlined in fn_8000FAE8; the weak copy of GetNodeMtx_unk(const char*) comes
// out behind fn_80012D34, so it is not used here). Name invented.
static inline MtxPtr NodeMtx_unk(atn::Model* model, const char* name) {
    return model->GetNodeMtx_unk(model->GetNodeNoByName(name, 0));
}

// inferred: end of the event: gives back to the character the state that fn_8000F1EC saved in m18 and m24
// (flags, control mode, motions, node edits, position, physics bones)
void Actor::fn_8000FAE8() {
    if (m18_0) {
        switch (m20) {
        case 7:
        case 1: {
            if (IsNoReset_unk(m18)) {
                break;
            }
            SetFlagBit_unk(GetChara_unk()->mFlags, 4, m18_16);
            GetChara_unk()->fn_800D246C(m18_17);
            GetChara_unk()->fn_8016E4C4(m18_18);
            SetFlagBit_unk(GetChara_unk()->mColli.mFlags, 1, m18_19);
            if (m18_20 == 1) {
                GetChara_unk()->mStatus.mParamB.m9C |= 1;
            } else {
                GetChara_unk()->mStatus.mParamB.m9C &= ~1;
            }
            if (m18_21 == 1) {
                GetChara_unk()->vf98();
            } else {
                GetChara_unk()->vf9C(0);
            }
            SetMotionCommands_unk(GetChara_unk(), m18_22 == 1);
            if (m18_8 == 6) {
                GetChara_unk()->fn_8016E970(m18_8);
                GetChara_unk()->fn_8016EB48(1, 1, 1);
            } else {
                GetChara_unk()->fn_8016E970(m18_8);
            }
            atn::Model* model = GetChara_unk()->GetModel_unk();
            for (int i = 0; i < 6; i++) {
                if ((unsigned int)(model->mTracks[i].m00 - 239) <= 79) {
                    model->fn_80097C08(i, GetChara_unk()->m484[0], 1.0f, 1, 0, 1, 0.1f);
                }
                model->mTracks[i].m14 = 0.1f;
            }
            if ((GetChara_unk()->mType == 0 || GetChara_unk()->mType == 3) &&
                (GetChara_unk()->mStatus.m0C & 0x20) == 0x20) {
                model->fn_80097C08(0, 0x2E, 1.0f, 0, 0, 1, 0.1f);
                model->mTracks[0].m08 = model->fn_80097D7C(0);
            }
            model->fn_80097CCC(4, 0.0f);
            model->fn_80097CCC(3, 0.0f);
            GetChara_unk()->m1188.ClearMotion(true);
            model->fn_80094420(m24.m00);
            GetChara_unk()->fn_80176DFC(0, 0, 0);
            for (int motion = 239; motion <= 318; motion++) {
                model->fn_80097A20(motion);
            }
            model->fn_8009373C("op_hand_line", 0);
            fn_80012D0C(0.3f);
            fn_80013530(0.3f);
            GetChara_unk()->m1188.m78 = 0;
            Clear1154_unk(GetChara_unk());
            if (m24.m0C == -1) {
                GetChara_unk()->fn_8014EEC4(0);
            } else {
                GetChara_unk()->fn_8014DEE4(m24.m0C, 0, 0);
            }
            if (GetSequence_unk()->m98_9) {
                GetChara_unk()->mPos = m24.m10;
                GetChara_unk()->mRot = m24.m1C;
                GetChara_unk()->fn_80144710();
                GetChara_unk()->GetModel_unk()->CalcMatrixStack(atn::ModelNodeCallback_unk());
                GetChara_unk()->fn_80148B38(0.0f);
            }
            GetChara_unk()->mFlag7 = 1;
            int i = 0;
            atn::FixedArray_unk<atn::PBoneInterface*, 8>& bones = GetChara_unk()->GetModel_unk()->m384;
            for (; i < (int)bones.size(); i++) {
                bones.mData[(unsigned int)i]->vf20(m24.m28[i]);
            }
            CharaTask* chara = GetChara_unk();
            CharaTask* const& mount = chara->m13FC;
            if (mount != 0) {
                chara->m13FC->fn_80176ACC();
                MtxPtr node = NodeMtx_unk(chara->m13FC->GetModel_unk(), "seatpoint");
                if (node != 0) {
                    chara->mF1C = (int)node;
                }
                SetCameraOffsetY_unk(10.0f);
            }
            m144 = 1;
            m145 = 1;
            m146 = 1;
            m188 = 1;
            break;
        }
        case 2:
            SetFlagBit_unk(m1C->mFlags, 4, m18_16);
            m1C->fn_800D246C(m18_17);
            ((GimmickCommon*)m1C)->m9C = m18_18;
            break;
        }
        m18_0 = 0;
    }
}

// inferred: moves the actor to `pos`
void Actor::fn_8001011C(const atn::Vector3& pos) {
    switch (m20) {
    case 7:
    case 1:
        GetChara_unk()->mPos = pos;
        break;
    case 2:
        ((GimmickCommon*)m1C)->m6C = pos;
        break;
    case 3: {
        atn::Model* model = ((Puppeteer<atn::Model>*)m1C)->GetTarget_unk();
        atn::Matrix3x4 m(model->mMtx);
        m.m[0][3] = pos.x;
        m.m[1][3] = pos.y;
        m.m[2][3] = pos.z;
        SetModelMtx_unk(model, m);
        ((Puppeteer<atn::Model>*)m1C)->m48->CalcMatrixStack(atn::ModelNodeCallback_unk());
        break;
    }
    case 4: {
        atn::Matrix3x4& m = ((DummyData*)m1C)->m18;
        m.m[0][3] = pos.x;
        m.m[1][3] = pos.y;
        m.m[2][3] = pos.z;
        break;
    }
    }
}

// inferred: position of the actor
atn::Vector3 Actor::fn_80010374() {
    switch (m20) {
    case 6:
        return lbl_807C7030;
    case 7:
    case 1:
        if (m1C != 0) {
            return ((Puppeteer<CharaTask>*)m1C)->m48->mPos;
        }
    case 2:
        if (m1C != 0) {
            return ((GimmickCommon*)m1C)->m6C;
        }
    case 3:
        if (m1C != 0) {
            return ((Puppeteer<atn::Model>*)m1C)->m48->mMtx.GetTrans_unk();
        }
    case 4:
        if (m1C != 0) {
            atn::Matrix3x4* mtx = &((DummyData*)m1C)->m18;
            return atn::Vector3(mtx->m[0][3], mtx->m[1][3], mtx->m[2][3]);
        }
    }
    return lbl_807C7030;
}

} // namespace Event
// inferred: as in gmk/Cannonball.cpp (out-of-line copy 0x8013C3B4 in game/CharaTask.cpp)
inline atn::Vector3 atn::Vector3::operator-() const {
    return atn::Vector3(-x, -y, -z);
}
namespace Event {

} // namespace Event
extern "C" void PSMTXRotRad(Mtx m, char axis, float rad);
// inferred: rotation matrix from euler angles, z then y then x (weak copy 0x800109E0)
extern "C" inline atn::Matrix3x4 fn_800109E0(const atn::Vector3& rot) {
    atn::Matrix3x4 m;
    m.SetIdentity();
    if (0.0f != rot.z) {
        Mtx t;
        Mtx r;
        PSMTXRotRad(r, 'z', rot.z);
        PSMTXConcat(m.m, r, t);
        __MtxCopy(m.m, t);
    }
    if (0.0f != rot.y) {
        Mtx t;
        Mtx r;
        PSMTXRotRad(r, 'y', rot.y);
        PSMTXConcat(m.m, r, t);
        __MtxCopy(m.m, t);
    }
    if (0.0f != rot.x) {
        Mtx t;
        Mtx r;
        PSMTXRotRad(r, 'x', rot.x);
        PSMTXConcat(m.m, r, t);
        __MtxCopy(m.m, t);
    }
    return m;
}
namespace Event {

// inferred: sets the rotation of the actor (radians; a model or a dummy keeps its translation); same body as
// fn_80010490, inlined in fn_80011420 (name invented)
// inferred: sets the rotation of a dummy, keeping its translation (name invented)
inline void SetRotKeepTrans_unk(DummyData* dummy, const atn::Vector3& rot) {
    atn::Vector3 t(dummy->m18.m[0][3], dummy->m18.m[1][3], dummy->m18.m[2][3]);
    dummy->m18 = fn_800109E0(rot);
    dummy->m18.m[0][3] = t.x;
    dummy->m18.m[1][3] = t.y;
    dummy->m18.m[2][3] = t.z;
}

inline void Actor::SetRotation_unk(const atn::Vector3& rot) {
    switch (m20) {
    case 7:
    case 1:
        ((Puppeteer<CharaTask>*)m1C)->m48->mRot = rot;
        break;
    case 2:
        ((GimmickCommon*)m1C)->m78 = rot;
        break;
    case 3: {
        atn::Matrix3x4 m = fn_800109E0(rot);
        atn::Vector3 t = ((Puppeteer<atn::Model>*)m1C)->GetTarget_unk()->mMtx.GetTrans_unk();
        m.m[0][3] = t.x;
        m.m[1][3] = t.y;
        m.m[2][3] = t.z;
        SetModelMtx_unk(((Puppeteer<atn::Model>*)m1C)->GetTarget_unk(), m);
        ((Puppeteer<atn::Model>*)m1C)->m48->CalcMatrixStack(atn::ModelNodeCallback_unk());
        break;
    }
    case 4:
        SetRotKeepTrans_unk((DummyData*)m1C, rot);
        break;
    }
}

// inferred: written out and not through SetRotation_unk: the original keeps the matrix of the case 3 at the
// top of the frame, as when the body sits one inline level higher than in fn_80011420
void Actor::fn_80010490(const atn::Vector3& rot) {
    switch (m20) {
    case 7:
    case 1:
        ((Puppeteer<CharaTask>*)m1C)->m48->mRot = rot;
        break;
    case 2:
        ((GimmickCommon*)m1C)->m78 = rot;
        break;
    case 3: {
        atn::Matrix3x4 m = fn_800109E0(rot);
        atn::Vector3 t = ((Puppeteer<atn::Model>*)m1C)->GetTarget_unk()->mMtx.GetTrans_unk();
        m.m[0][3] = t.x;
        m.m[1][3] = t.y;
        m.m[2][3] = t.z;
        SetModelMtx_unk(((Puppeteer<atn::Model>*)m1C)->GetTarget_unk(), m);
        ((Puppeteer<atn::Model>*)m1C)->m48->CalcMatrixStack(atn::ModelNodeCallback_unk());
        break;
    }
    case 4:
        SetRotKeepTrans_unk((DummyData*)m1C, rot);
        break;
    }
}

// inferred: rotation of the z axis of a matrix (inlined; name invented)
inline atn::Vector3 ZRotation_unk(const atn::Matrix3x4& m) {
    return atn::Vector3(m.m[2][0], m.m[2][1], m.m[2][2]).ToRotation_unk();
}

// inferred: rotation of the actor (radians; for a model or a dummy, from the z axis of its matrix)
atn::Vector3 Actor::fn_80010B68() const {
    switch (m20) {
    case 6:
        return lbl_807C7030;
    case 7:
    case 1: {
        Puppeteer<CharaTask>* p = (Puppeteer<CharaTask>*)m1C;
        if (p != 0) {
            return p->m48->mRot;
        }
        break;
    }
    case 2: {
        GimmickCommon* g = (GimmickCommon*)m1C;
        if (g != 0) {
            return g->m78;
        }
        break;
    }
    case 3: {
        Puppeteer<atn::Model>* p = (Puppeteer<atn::Model>*)m1C;
        if (p != 0) {
            return -p->GetTarget_unk()->mMtx.GetRow_unk(2).ToRotation_unk();
        }
        break;
    }
    case 4: {
        DummyData* d = (DummyData*)m1C;
        if (d != 0) {
            return ZRotation_unk(d->m18);
        }
        break;
    }
    }
    return lbl_807C7030;
}

// inferred: places the actor on the matrix `mtx`, optionally relative to the node matrix `node`
// inferred: `mtx` without const (its loads stay between the stores) and by value in SetMtx_unk; the empty cases return
void Actor::fn_8001122C(MtxPtr node, int arg2, int arg3, atn::Matrix3x4& mtx) {
    switch (m20) {
    case 7:
    case 1: {
        ((Puppeteer<CharaTask>*)m1C)->SetMtx_unk(mtx);
        ((Puppeteer<CharaTask>*)m1C)->SetNode_unk(node, arg2, arg3);
        break;
    }
    case 2:
        return;
    case 3:
        ((Puppeteer<atn::Model>*)m1C)->SetNode_unk(node, arg2, arg3);
        break;
    case 4:
        return;
    }
}

} // namespace Event
// inferred: *this = m * *this (weak copy 0x80011410)
inline void atn::Vector3::fn_80011410(const atn::Matrix3x4& m) {
    PSMTXMultVec(m.m, this, this);
}
namespace Event {

// inferred: front of the actor (z axis of its rotation)
// inferred: const (the original loads m20 before saving r31)
atn::Vector3 Actor::fn_800112E0() const {
    atn::Vector3 front;
    switch (m20) {
    case 7:
    case 1: {
        CharaTask* chara = ((Puppeteer<CharaTask>*)m1C)->m48;
        front.Set_unk(0.0f, 0.0f, 1.0f);
        atn::Matrix3x4 m;
        m.SetRotationY_unk(chara->mRot.y);
        front.fn_80011410(m);
        break;
    }
    case 2: {
        front.Set_unk(0.0f, 0.0f, 1.0f);
        atn::Matrix3x4 m;
        m.SetRotationY_unk(((GimmickCommon*)m1C)->m78.y);
        front.fn_80011410(m);
        break;
    }
    case 3: {
        atn::Matrix3x4& m = ((Puppeteer<atn::Model>*)m1C)->m48->mMtx;
        float z = m.m[2][2];
        float y = m.m[2][1];
        float x = m.m[2][0];
        front.Set_unk(x, y, z);
        break;
    }
    case 4: {
        atn::Matrix3x4& m = ((DummyData*)m1C)->m18;
        front.Set_unk(m.m[2][0], m.m[2][1], m.m[2][2]);
        break;
    }
    default:
        front = lbl_807C7030;
        break;
    }
    return front;
}

// inferred: sets the rotation of the actor around y
void Actor::fn_80011420(float yaw) {
    atn::Vector3 rot(0.0f, 0.0f, 0.0f);
    rot.y = yaw;
    SetRotation_unk(rot);
}

// inferred: rotation of the actor around y
float Actor::fn_80011964() {
    switch (m20) {
    case 6:
        return 0.0f;
    case 7:
    case 1:
        return GetChara_unk()->mRot.y;
    case 2:
        return ((GimmickCommon*)m1C)->m78.y;
    }
    return 0.0f;
}

// inferred: number of equipment slots (CostumeEditChara calls it)
extern "C" unsigned int fn_800119B8() {
    return 8;
}

// inferred: plays the motion `motion` on the actor (Event::BehaviorGesture): `kind` picks the track of a
// character (0 the base one, or the fifth when the motion is of type 4; 2 and 3 fixed), `seqp` is the
// sequence holding the motion data (Event::Sequence)
void Actor::fn_800119C0(int kind, int motion, int arg3, int frames, void* seqp, int track, int arg7, float speed,
                        float frame) {
    Sequence* seq = (Sequence*)seqp;
    if (m20 == 7 || m20 == 1) {
        atn::Model* model = fn_8001296C();
        if ((unsigned int)(motion - 239) <= 79) {
            MotionData* data = seq->mC4.Find_unk(motion);
            if (data == 0) {
                return;
            }
            model->fn_80097A9C(motion, &data->m18->mMotion);
        }
        int t; // inferred: track of the motion (a local: the case 1 keeps its compare)
        switch (kind) {
        case 0: {
            atn::LH_Motion* m = static_cast<atn::LH_Motion*>(model->fn_80097D40(motion));
            if (m != 0 && m->fn_804768D0() == 4) {
                t = 4;
            } else {
                t = track;
            }
            break;
        }
        case 1:
            t = track;
            break;
        case 2:
            t = 3;
            break;
        case 3:
            t = 4;
            break;
        default:
            t = track;
            break;
        }
        model->m34C = 1;
        model->mTracks[t].m20 = 1.0f;
        model->fn_80097C08(t, motion, 0.0f, arg3, 1, arg7, 0.1f);
        model->mTracks[t].m0C = speed;
        model->mTracks[t].m14 = frames == 0 ? 1.0f : 1.0f / frames;
        model->mTracks[t].m08 = frame;
    } else if (m20 == 2) {
        if (motion < 239) {
            return;
        }
        atn::Model* model = fn_8001296C();
        model->fn_80097A9C(motion - 229, &seq->mC4.Find_unk(motion)->m18->mMotion);
        model->m34C = 1;
        model->mTracks[0].m20 = 1.0f;
        model->fn_80097C08(0, motion - 229, 0.0f, arg3, 1, 1, 0.1f);
        model->mTracks[0].m0C = speed;
        model->mTracks[0].m14 = 1.0f / frames;
        model->mTracks[0].m08 = frame;
    } else if (m20 == 3) {
        if (motion < 239) {
            return;
        }
        int slot = motion - 239;
        atn::Model* model = fn_8001296C();
        model->fn_80097A9C(slot, &seq->mC4.Find_unk(motion)->m18->mMotion);
        m58 = model->mTracks[0].m00;
        model->m34C = 1;
        model->mTracks[0].m20 = 1.0f;
        model->fn_80097C08(0, slot, 0.0f, arg3, 1, arg7, 0.1f);
        model->mTracks[0].m0C = speed;
        model->mTracks[0].m14 = frames == 0 ? 1.0f : 1.0f / frames;
        model->mTracks[0].m08 = frame;
    }
}


// inferred: character of a puppet (0 if none), the pointer by reference: it is read again for the model (0x80011EE0 r4,
// 0x80011F34 r3). Name invented.
template <class T>
static inline CharaTask* CharaOf_unk(T* const& puppet) {
    return puppet != 0 ? ((Puppeteer<CharaTask>*)puppet)->m48 : 0;
}

// inferred: plays the facial motion `face` (the motions 239-318 are copied from the motion data of the
// sequence first)
void Actor::fn_80011E98(int face, Sequence* seq, int eyes, int head, int hair, float speed) {
    if (m20 != 7 && m20 != 1) {
        return;
    }
    CharaTask* chara = CharaOf_unk(m1C);
    if (chara != 0) {
        atn::Model* model = fn_8001296C();
        if ((unsigned int)(face - 239) <= 79) {
            MotionData* data = seq->mC4.Find_unk(face);
            if (data == 0) {
                return;
            }
            model->fn_80097A9C(face, &data->m18->mMotion);
        }
        bool eyesOn = eyes ? true : false;
        bool headOn = head ? true : false;
        CharaFaceControl* control = &chara->m1188;
        control->SetMotion(face, eyesOn, headOn, hair ? true : false, speed, 0.0f);
    }
}

// inferred: motion of the slot `slot` of a character (inlined; name invented)
static inline int MotionOf_unk(CharaTask* chara, int slot) {
    return chara->m484[slot];
}

// inferred: plays the motion of the slot `slot` of the character on track 0
void Actor::fn_80012054(int slot, int arg2, int frames, float speed, float frame) {
    if (m20 == 7 || m20 == 1) {
        int motion = MotionOf_unk(GetChara_unk(), slot);
        atn::Model* model = fn_8001296C();
        m58 = model->mTracks[0].m00;
        model->m34C = 1;
        model->mTracks[0].m20 = 1.0f;
        model->fn_80097C08(0, motion, 0.0f, arg2, 1, 1, 0.1f);
        model->mTracks[0].m0C = speed;
        model->mTracks[0].m14 = frames == 0 ? 1.0f : 1.0f / frames;
        model->mTracks[0].m08 = frame;
    }
}

// inferred: sets the speed of the motion `motion` from the distance moved
void Actor::fn_800121F0(int motion, float distance) {
    if (m20 == 7 || m20 == 1) {
        atn::Model* model = m1C != 0 ? GetChara_unk()->GetModel_unk() : 0;
        atn::LoadHandle* handle = model->fn_80097D40(motion);
        CharaMoveParam_unk* info = handle != 0 ? fn_802096A8(handle->fn_80473F18()) : 0;
        model->mTracks[0].m0C = info != 0 ? distance / info->mSpeed : 0.0f;
    }
}

// inferred: how the track `track` is stopped (inlined; name invented)
inline int GetTrackMode_unk(atn::Model* model, int track, int motion) {
    switch (track) {
    case 0: {
        atn::LH_Motion* handle = (atn::LH_Motion*)model->fn_80097D40(motion);
        if (handle != 0) {
            if (handle->fn_804768D0() == 4) {
                return 4;
            }
            return 0;
        }
        break;
    }
    case 1:
        return 0;
    case 2:
        return 3;
    case 3:
        return 4;
    }
    return 0;
}

// inferred: stops the track `track` of the actor in `frames` frames (back to the motion saved by
// fn_80012054 for track 0)
void Actor::fn_80012294(int track, int motion, int frames) {
    switch (m20) {
    default:
        if (m20 != 1) {
            break;
        }
        // inferred: kind 1 as kind 7 (the original tests 7, 3 and then 1)
    case 7: {
        atn::Model* model = m1C != 0 ? GetChara_unk()->GetModel_unk() : 0;
        int mode = GetTrackMode_unk(model, track, motion);
        if (mode == 3 || mode == 4) {
            model->fn_80097CCC(mode, 1.0f / frames);
        } else {
            model->m34C = 1;
            model->mTracks[0].m20 = 1.0f;
            model->mTracks[0].m0C = 1.0f;
            model->mTracks[0].m14 = 1.0f / frames;
            model->fn_80097C08(0, m58 != -1 ? m58 : 2, 0.0f, 1, 1, 1, 0.1f);
        }
        break;
    }
    case 3:
        if (track == 0) {
            atn::Model* model = fn_8001296C();
            model->m34C = 1;
            model->mTracks[0].m20 = 1.0f;
            model->mTracks[0].m0C = 1.0f;
            model->mTracks[0].m14 = 1.0f / frames;
            model->fn_80097C08(0, m58 == -1 ? 0 : m58, 0.0f, 1, 1, 1, 0.1f);
        }
        break;
    }
}

// inferred: the character driven by a character actor (kinds 1 and 7)
inline CharaTask* Actor::GetChara_unk() {
    return ((Puppeteer<CharaTask>*)m1C)->m48;
}

void Actor::fn_80012540(int arg) {
    if (m20 == 7 || m20 == 1) {
        GetChara_unk()->fn_80176DFC(arg, arg, 0);
    }
}

void Actor::fn_8001256C(int show) {
    switch (m20) {
    case 7:
    case 1:
        GetChara_unk()->fn_8016E5F0(show);
        break;
    case 2:
        ((GimmickCommon*)m1C)->m9C = show;
        break;
    case 3:
        ((Puppeteer<atn::Model>*)m1C)->SetFlag0_unk(show);
        break;
    }
}

void Actor::fn_800125C8(int on) {
    if (m20 == 7 || m20 == 1) {
        CharaTask* chara = ((Puppeteer<CharaTask>*)m1C)->m48;
        if (on != 0) {
            chara->mColli.mFlags |= 1;
        } else {
            chara->mColli.mFlags &= ~1;
        }
    }
}

atn::ColliCapsule* Actor::fn_8001260C() {
    if (m20 == 7 || m20 == 1) {
        return &GetChara_unk()->mColli;
    }
    return 0;
}

void Actor::fn_80012638(int on) {
    if (m20 == 7 || m20 == 1) {
        if (on != 0) {
            GetChara_unk()->vf98();
        } else {
            GetChara_unk()->vf9C(0);
        }
    }
}

// inferred: sends the message `msg` to a gimmick actor (or sets its state)
void Actor::fn_8001268C(int msg, int state) {
    if (m20 == 2) {
        if (state != 0) {
            ((GimmickCommon*)m1C)->vf70(msg);
        } else {
            GimmickMsg_unk m(msg);
            ((GimmickCommon*)m1C)->vf40(&m);
        }
    }
}

void Actor::fn_8001271C(int on) {
    switch (m20) {
    case 7:
    case 1:
        GetChara_unk()->m1220.m10 = on != 0;
        break;
    case 2: {
        GimmickCommon* gimmick = (GimmickCommon*)m1C;
        gimmick->mB0.mEnabled = on;
        if (gimmick->mE4 != 0) {
            gimmick->mE4->m50 = on;
        }
        break;
    }
    }
}

void Actor::fn_80012774(int on) {
    switch (m20) {
    case 7:
    case 1:
        GetChara_unk()->m1220.m11 = on != 0;
        break;
    case 2: {
        GimmickCommon* gimmick = (GimmickCommon*)m1C;
        gimmick->mB0.mSoundOn = on;
        if (gimmick->mE4 != 0) {
            gimmick->mE4->m54 = on;
        }
        break;
    }
    }
}

int Actor::fn_800127CC(int id, int b) {
    if (id == -1 || b == -1) {
        return 0;
    }
    FixedArray_unk<chr::CharaPart_unk*, 8>& parts = GetChara_unk()->mParts;
    for (int i = 0; i < (int)parts.mSize; i++) {
        if (id == parts.mData[(unsigned int)i]->m04) {
            return 1;
        }
    }
    return 0;
}

void Actor::fn_8001282C(int id, int b) {
    if (m20 == 7 || m20 == 1) {
        if (id == -1) {
            CharaTask* chara = GetChara_unk();
            if (chara->m648 != 0) {
                chara->fn_8014EEC4(0);
            }
        } else {
            fn_800127CC(id, b);
            CharaTask* chara = GetChara_unk();
            int i;
            FixedArray_unk<chr::CharaPart_unk*, 8>& parts = chara->mParts;
            for (i = 0; i < (int)parts.mSize; i++) {
                if (id == parts.mData[(unsigned int)i]->m04) {
                    chara->fn_8014DEE4(i, 0, 0);
                    return;
                }
            }
        }
    }
}

CharaTask* Actor::fn_800128FC() {
    if (m20 == 7 || m20 == 1) {
        if (m1C != 0) {
            return GetChara_unk();
        }
        return 0;
    }
    return 0;
}

CharaTask* Actor::fn_80012934() {
    if (m20 == 7 || m20 == 1) {
        if (m1C != 0) {
            return GetChara_unk();
        }
        return 0;
    }
    return 0;
}

// inferred: model of the actor (same code as fn_80012A1C; the compiler inlines it in fn_800119C0 and fn_80012054, which
// are in front of it: the weak copy of vf38 comes out behind this function, 0x80012A14)
atn::Model* Actor::fn_8001296C() {
    switch (m20) {
    case 7:
    case 1:
        if (m1C != 0) {
            return GetChara_unk()->GetModel_unk();
        }
        return 0;
    case 2:
        return m1C != 0 ? ((GimmickCommon*)m1C)->vf38() : 0;
    case 3:
        if (m1C != 0) {
            return ((Puppeteer<atn::Model>*)m1C)->m48;
        }
        return 0;
    case 4:
    case 6:
        return 0;
    }
    return 0;
}

atn::Model* Actor::fn_80012A1C() {
    switch (m20) {
    case 7:
    case 1:
        if (m1C != 0) {
            return GetChara_unk()->GetModel_unk();
        }
        return 0;
    case 2:
        if (m1C != 0) {
            return ((GimmickCommon*)m1C)->vf38();
        }
        return 0;
    case 3:
        if (m1C != 0) {
            return ((Puppeteer<atn::Model>*)m1C)->m48;
        }
        return 0;
    case 4:
    case 6:
        return 0;
    }
    return 0;
}

// inferred: matrix of the node `node` (name hash) of the actor, its world matrix for 0
// inferred: const (the original loads m20 before saving r31 and r30)
MtxPtr Actor::fn_80012AC4(unsigned int node) const {
    switch (m20) {
    case 7:
    case 1:
        if (node != 0) {
            return ((Puppeteer<CharaTask>*)m1C)->m48->GetModel_unk()->GetNodeMtxByHash_unk(node);
        }
        return ((Puppeteer<CharaTask>*)m1C)->m48->GetModel_unk()->mMtx.m;
    case 2:
        if (node != 0) {
            return ((GimmickCommon*)m1C)->vf38()->GetNodeMtxByHash_unk(node);
        }
        return ((GimmickCommon*)m1C)->vf38()->mMtx.m;
    case 3:
        if (node != 0) {
            return ((Puppeteer<atn::Model>*)m1C)->m48->GetNodeMtxByHash_unk(node);
        }
        return ((Puppeteer<atn::Model>*)m1C)->m48->mMtx.m;
    case 4:
        return ((DummyData*)m1C)->m18.m;
    }
    return 0;
}

// inferred: never called (the linker removes it): first use of `+=` (weak copy 0x80012C88, behind fn_80012AC4). Name invented.
void Actor::Offset_unk(const atn::Vector3& v) {
    mC4 += v;
}

void Actor::fn_80012CBC(const atn::Vector3& pos, float speed) {
    if (m20 == 7 || m20 == 1) {
        GetChara_unk()->mLook.fn_80129954(pos, speed);
    }
}

void Actor::fn_80012CE4(const atn::Vector3& pos, float speed) {
    if (m20 == 7 || m20 == 1) {
        GetChara_unk()->mLook.fn_80129930(pos, speed);
    }
}

void Actor::fn_80012D0C(float speed) {
    if (m20 == 7 || m20 == 1) {
        GetChara_unk()->mLook.fn_80129A48(speed);
    }
}

// ---- fn_80012D34 and its helpers (over the inlining budget: weak copies at 0x800132EC-0x80013484) ----
} // namespace Event
// inferred: *this = m * *this (declared in math/Vec.h; weak copy 0x80011410)
// inferred: the vectors differ (weak copy 0x80013444)
extern "C" inline int fn_80013444(const atn::Vector3* a, const atn::Vector3* b) {
    return !(a->x == b->x && a->y == b->y && a->z == b->z);
}
extern "C" atn::Vector3 lbl_807C7030; // inferred: zero vector
namespace Event {

// inferred: name of the model file of a part of the costume of the hero ("pc101_up_.chr"...). Not in the
// .dol (no callers: the linker strips it); it is here for its literals, which the original pool has
// between "seatpoint" and "eye_R"
extern "C" char* strcpy(char* dst, const char* src);
extern "C" char* strcat(char* dst, const char* src);
void MakeCostumePartName_unk(char* name, int part) {
    strcpy(name, "");
    strcat(name, "pc101_");
    if (part == 0) {
        strcat(name, "up_");
    } else if (part == 1) {
        strcat(name, "lo_");
    } else if (part == 2) {
        strcat(name, "wa_");
    } else {
        strcat(name, "ga_");
    }
    strcat(name, ".chr");
}

// inferred: turns the eyes of the character towards a point (the camera, limited to `angle` around the eye
// direction), or the head of another actor towards `target`
void Actor::fn_80012D34(Actor* target, int node, const atn::Vector3& cam, int arg4, const atn::Vector3& jitter,
                        int arg6, float weight, float angle) {
    if (m20 != 7 && m20 != 1) {
        return;
    }
    if (arg6 != 0) {
        atn::Vector3 pos(cam);
        atn::Matrix3x4* eye = (atn::Matrix3x4*)fn_800128FC()->GetModel_unk()->GetNodeMtx_unk("eye_R");
        atn::Vector3 diff = pos - eye->GetTrans_unk();
        atn::Vector3 dir(0.0f, 0.0f, diff.Length_unk());
        dir.fn_80011410(eye->GetRotation_unk());
        atn::Vector3 aim = (cam - eye->GetTrans_unk()).ToRotation_unk();
        float dx = atn::WrapAngle_unk(aim.x - dir.ToRotation_unk().x);
        float dy = atn::WrapAngle_unk(aim.y - dir.ToRotation_unk().y);
        if ((atn::Abs_unk(dx) <= angle && atn::Abs_unk(dy) <= angle) || fn_80011220(angle) < 1.1920929e-07f) {
            pos = cam;
        } else {
            atn::Vector3 rot(angle, angle, 0.0f);
            if (atn::Abs_unk(dx) <= angle) {
                rot.x = dx;
            } else if (dx <= 0.0f) {
                rot.x *= -1.0f;
            }
            if (atn::Abs_unk(dy) <= angle) {
                rot.y = dy;
            } else if (dy <= 0.0f) {
                rot.y *= -1.0f;
            }
            dir.fn_80011410(fn_800109E0(rot));
            pos = eye->GetTrans_unk() + dir;
        }
        if (fn_80013444(&jitter, &lbl_807C7030)) {
            atn::Vector3 base = fn_80010374();
            atn::Vector3 d = pos - base;
            d.fn_80011410(fn_800109E0(jitter));
            pos = base + d;
        }
        fn_800134E0(pos, weight);
    } else if (target->fn_80012A1C() != 0) {
        atn::Matrix3x4* mtx = (atn::Matrix3x4*)target->fn_80012A1C()->GetNodeMtxByHash_unk(node);
        if (mtx == 0) {
            return;
        }
        atn::Vector3 aim(0.0f, 0.0f, 0.0f);
        if (arg4 != 0) {
            atn::Vector3 d(0.0f, 0.0f, 0.0f);
            if (fn_80013444(&cam, &lbl_807C7030)) {
                atn::Vector3 base = fn_80010374();
                d = mtx->GetTrans_unk() - base;
                d.fn_80011410(fn_800109E0(cam));
                d += base;
                d -= mtx->GetTrans_unk();
                aim = d;
            }
        } else {
            aim += cam;
        }
        if (fn_80013444(&jitter, &lbl_807C7030)) {
            atn::Vector3 d(0.0f, 0.0f, 0.0f);
            atn::Vector3 base = fn_80010374();
            d = mtx->GetTrans_unk() + aim - base;
            d.fn_80011410(fn_800109E0(jitter));
            d += base;
            d -= mtx->GetTrans_unk();
            aim = d;
        }
        fn_80013508((float*)mtx, aim, weight);
    } else {
        atn::Vector3 base = fn_80010374();
        atn::Vector3 pos = target->fn_80010374();
        if (arg4 != 0) {
            pos = cam + jitter;
            fn_800134B8(pos, weight);
        } else {
            pos += cam;
            if (fn_80013444(&jitter, &lbl_807C7030)) {
                atn::Vector3 d = pos - base;
                d.fn_80011410(fn_800109E0(jitter));
                pos = base + d;
            }
            fn_800134E0(pos, weight);
        }
    }
}

void Actor::fn_800134B8(const atn::Vector3& pos, float speed) {
    if (m20 == 7 || m20 == 1) {
        GetChara_unk()->mLook.fn_8012ABD0(pos, speed);
    }
}

void Actor::fn_800134E0(const atn::Vector3& pos, float speed) {
    if (m20 == 7 || m20 == 1) {
        GetChara_unk()->mLook.fn_8012ABF4(pos, speed);
    }
}

void Actor::fn_80013508(float* target, const atn::Vector3& pos, float speed) {
    if (m20 == 7 || m20 == 1) {
        GetChara_unk()->mLook.fn_8012AC18(target, pos, speed);
    }
}

void Actor::fn_80013530(float speed) {
    if (m20 == 7 || m20 == 1) {
        GetChara_unk()->mLook.fn_8012AC40(speed);
    }
}

// inferred: colour of a material in floats (name invented)
static inline ColorF_unk MatColor_unk(GXColor c) {
    return ColorF_unk(c);
}
// inferred: restores the material colours of the model from the ones saved by Actor::vf08 (m158/m164 copied
// to m170/m17C) and sets them back on the materials (ActionActorMaterial::vf0C)
void Actor::fn_80013558() {
    // inferred: m17C is emptied before the count of m170 is put to 0: the original loads m170 (lwz r0,372) and m17C
    // (lwz r4,384) first and subtracts later (0x8001357C-0x80013594); two clear() swap r0/r4 in either order
    unsigned int count = m170.mSize;
    m17C.clear();
    unsigned int& size = m170.mSize;
    size -= count;
    atn::Model::Res_unk* res = ((Puppeteer<CharaTask>*)m1C)->GetTarget_unk()->GetModel_unk()->GetRes_unk();
    if (res != 0) {
        for (int i = 0; i < res->m30; i++) {
            m170.push_back(m158[i]);
            m17C.push_back(m164[i]);
            unsigned int hash = fn_800DC6B4(res->m50[i]);
            Material_unk* mat = ((Puppeteer<CharaTask>*)m1C)->GetTarget_unk()->GetModel_unk()->fn_800929C0(hash);
            ((Puppeteer<CharaTask>*)m1C)->GetTarget_unk()->GetModel_unk()->fn_80094958(res->m50[i], &m158[i], &MatColor_unk(mat->m20), &MatColor_unk(mat->m1C));
        }
    }
}

} // namespace Event
