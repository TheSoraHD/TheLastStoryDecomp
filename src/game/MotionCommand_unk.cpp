#include "std/string.h"
#include "std/vector.h"

namespace std {

// inferred: std::vector<std::string> with push_back defined in the class (the members used here, as in std/vector.h, which
// defines it out of the class): its weak copy 0x801207D4 comes out between those of size and empty, as in the original,
// and keeps its name (the other units use this copy)
template <class C, class R, class A>
class vector<basic_string<C, R, A> > : public __vec_imp_unk<basic_string<C, R, A> > {
public:
    typedef basic_string<C, R, A> T;
    typedef unsigned int size_type;
    vector() {}
    vector(const vector& x);
    ~vector() {}
    vector& operator=(const vector&);
    T* begin() { return this->mData; }
    T* end() { return this->mData + this->mSize; }
    size_type size() const { return this->mSize; }
    size_type capacity() const { return this->mCap; }
    bool empty() const { return this->mSize == 0; }
    T& operator[](size_type i) { return this->mData[i]; }
    const T& operator[](size_type i) const { return this->mData[i]; }
    size_type max_size() const { return size_type(-1) / sizeof(T); }
    void push_back(const T& x) {
        size_type n = size();
        this->__push_unk(n, x);
    }
    void __push_unk(size_type, const T&);
    void __swap_out_unk(__vec_split_unk<T>&);
    size_type __grow_cap_unk(size_type n);
    static T* __allocate(size_type n) {
        T* p = (T*)::operator new(n * sizeof(T));
        if (p == 0) {
            __msl_error("Memory allocation failure");
        }
        return p;
    }
};

template <class C, class R, class A>
unsigned int vector<basic_string<C, R, A> >::__grow_cap_unk(size_type n) {
    if (n > max_size() - this->mCap) {
        __msl_error("vector length error");
    }
    size_type cap = this->mCap;
    if (cap < max_size() / 3) {
        cap += __vec_max_unk(size_type((cap + 1) * 3 / 5), n);
    } else if (cap < max_size() / 3 * 2) {
        cap += __vec_max_unk(size_type((cap + 1) / 2), n);
    } else {
        cap = max_size();
    }
    if (cap > max_size()) {
        __msl_error("vector length error");
    }
    return cap;
}

} // namespace std

#include "atn/RenderSetting_unk.h"
#include "atn/SoundRef.h"
#include "game/CharaTask.h"
#include "game/GameTask.h"
#include "atn/SoundManager.h"
#include "game/MotionCmdData_unk.h"
#include "game/ColliAttrManager.h"
#include "db/MotionCommandCommon.h"
#include "atn/Csv.h"
#include "atn/LH_Motion.h"
#include "std/vector_string.h"
#include "std/vector_string_push_unk.h"
#include "std/string_members.h"
#include "game/MapTask.h"
#include "atn/EffectManager.h"

extern "C" int strcmp(const char* a, const char* b);
extern "C" int strncmp(const char* a, const char* b, unsigned long n);
extern "C" int atoi(const char* s);
extern "C" float fn_800DC288(const char* s);        // inferred: string to float
extern "C" unsigned int fn_800DC6B4(const char* s); // inferred: string hash
extern "C" unsigned int fn_800DC12C(const char* s); // inferred: string to flags
extern "C" const char* fn_80218218(int motion);     // inferred: motion name

extern "C" atn::EffectManager* lbl_8087F3C0;
#include "math/Color4f_unk.h"
extern "C" void fn_80232B7C(const void* owner, int group);
extern "C" atn::SoundRef fn_800C344C(const char* name, const void* pos, int arg2, int arg3, float volume);

extern "C" atn::RenderConfig* lbl_8087EFA8;
inline float atn::RenderConfig::GetFrameSpeed_unk() const {
    return m3A4;
}
// inferred: starts a shake of the field camera (GameCamera::mShake; name invented)
static inline void SetShake_unk(GameTask* task, int type, int frames, float power, float speed) {
    CameraShake_unk& shake = task->mCamera.mShake;
    shake.mFrame = type;
    shake.mLength = frames;
    shake.mWidth = power;
    shake.mHeight = speed;
}
extern "C" GameTask* lbl_8087F430;

// inferred: names of the command types and the areas (rodata tables 0x807370E8 and 0x80737118)
static const char* const sTypeNames[8] = {"EFF_ATR", "EFF", "EFP", "EFP_LOOP", "SE_ATR", "SE", "SE_LOOP", "SHAKE"};
static const char* const sAreaNames[3] = {"ALL", "TOWN", "DUNGEON"};

// inferred: explicit specialization with the body of atn/static_string.h: its weak copy 0x8012044C is the first one
// after fn_8011FFF8, before those of the templates
namespace atn {
template <>
inline static_string<32>& static_string<32>::operator=(const char* str) {
    if (str != mStr) {
        memcpy(mStr, str, strlen(str) + 1);
    }
    return *this;
}
} // namespace atn

// inferred: index of `name` in `table`, -1 if missing
extern "C" int fn_8011FF78(const char* name, const char* const* table, int count) {
    for (int i = 0; i < count; i++) {
        if (strcmp(name, table[i]) == 0) {
            return i;
        }
    }
    return -1;
}

// inferred: over the inlining budget: like the original it calls the inlines out of line (weak copies 0x8012044C-0x80120F4C).
// The locals declared at the top and the unsigned count give the registers of the original
extern "C" void fn_8011FFF8(atn::MotionCommandData* data, void* buffer, int size) {
    unsigned int index;
    const char* res;
    const char* field;
    atn::Csv csv((const char*)buffer, size);
    unsigned int count = 0;
    while (csv.fn_8005BBF8() != 0) {
        if (*csv.fn_8005B9CC() == ';') {
            continue;
        }
        if (*csv.fn_8005B9CC() == '\0') {
            continue;
        }
        count++;
    }
    data->mEntries.Resize_unk(count, 0, 0);
    std::vector<std::string> effects;
    std::vector<std::string> efps;
    std::vector<std::string> names;
    csv.SetData((const char*)buffer, size);
    index = 0;
    while (csv.fn_8005BBF8() != 0) {
        field = csv.fn_8005B9CC();
        if (*field == ';') {
            continue;
        }
        int byName = atoi(field);
        const char* motion = csv.fn_8005B9CC();
        if (*motion == '\0') {
            continue;
        }
        atn::MotionCommandData::Command& entry = data->mEntries[index++];
        entry.mByName = byName;
        entry.m04 = fn_800DC6B4(motion);
        entry.mFrame = atoi(csv.fn_8005B9CC());
        entry.mType = fn_8011FF78(csv.fn_8005B9CC(), sTypeNames, 8);
        entry.mArea = fn_8011FF78(csv.fn_8005B9CC(), sAreaNames, 3);
        res = csv.fn_8005B9CC();
        switch (entry.mType) {
        case 1:
            entry.mIndex = effects.size();
            effects.push_back(std::string(res));
            break;
        case 2:
        case 3:
            entry.mIndex = efps.size();
            efps.push_back(std::string(res));
            break;
        case 0:
        case 4:
        case 5:
        case 6:
            entry.mIndex = names.size();
            names.push_back(std::string(res));
            break;
        case 7:
            entry.mIndex = 0;
            break;
        default:
            entry.mIndex = -1;
            break;
        }
        entry.mOffset.x = fn_800DC288(csv.fn_8005B9CC());
        entry.mOffset.y = fn_800DC288(csv.fn_8005B9CC());
        entry.mOffset.z = fn_800DC288(csv.fn_8005B9CC());
        entry.mScale = fn_800DC288(csv.fn_8005B9CC());
        entry.mUseNode = atoi(csv.fn_8005B9CC());
        entry.mNode = fn_800DC6B4(csv.fn_8005B9CC());
        entry.mFlags = fn_800DC12C(csv.fn_8005B9CC());
    }
    if (!effects.empty()) {
        data->mEffects.Resize_unk(effects.size(), 0, 0);
        for (unsigned int i = 0; i < effects.size(); i++) {
            data->mEffects[i].LoadRequest(effects[i].c_str());
        }
    }
    if (!efps.empty()) {
        data->mEfps.Resize_unk(efps.size(), 0, 0);
        for (unsigned int i = 0; i < efps.size(); i++) {
            data->mEfps[i].LoadRequest(efps[i].c_str());
        }
    }
    if (!names.empty()) {
        data->mNames.Resize_unk(names.size(), 0, 0);
        for (unsigned int i = 0; i < names.size(); i++) {
            data->mNames[i] = names[i].c_str();
        }
    }
}


MotionCommand_unk::MotionCommand_unk()
    : mChara(0), m0C(0), m10(1), m11(1), m12(1), m20(0), m24(0), m2C(0), m30(0) {}

MotionCommand_unk::~MotionCommand_unk() {}

void MotionCommand_unk::fn_801210B4(const char* path) {
    mLoader.vf0C(path);
}

int MotionCommand_unk::fn_801210C4() {
    if (mLoader.fn_80473F50() == 0) {
        m20 = (atn::MotionCommandData*)mLoader.fn_80476CE4();
        return 0;
    }
    return 1;
}

void MotionCommand_unk::fn_80121114(CharaTask* chara) {
    mChara = chara;
}


// inferred: hashes of node names (.sbss 0x8087F078-0x8087F080, set by the static initializer)
static unsigned int sLeftFoot = fn_800DC6B4("leftfoot");
static unsigned int sRightFoot = fn_800DC6B4("rightfoot");
static const unsigned int sParts[1] = {fn_800DC6B4("$weapon")};

// inferred: 0 for the weapon node, -1 for the body (name invented)
inline int GetPart_unk(unsigned int node) {
    for (int i = 0; i < 1; i++) {
        if (node == sParts[i]) {
            return i;
        }
    }
    return -1;
}

void MotionCommand_unk::fn_8012111C() {
    if (m10 == 0) {
        return;
    }
    atn::Model* model = mChara->GetModel_unk();
    int count = model->fn_8013C3DC();
    m08 = 0;
    if (count > 1) {
        float max = 0.0f;
        for (int i = 0; i < count; i++) {
            if (model->fn_8013C3E4(i) > max) {
                max = model->fn_8013C3E4(i);
                m08 = i;
            }
        }
    }
    int motion = model->fn_80139F2C(m08);
    if (motion != m04) {
        if (m24 != 0) {
            if (lbl_8087F3C0 != 0) {
                lbl_8087F3C0->fn_80239DAC(m24, m04, 1);
            }
            m24 = 0;
        }
        if (m28.mPtr != 0) {
            m28.fn_800CB5C8(15, 0);
            m2C = 0;
        }
        m04 = motion;
    }
    if (mChara->mType == 0 && lbl_8087EFE8 != 0) {
        lbl_8087EFE8->m34C8 = 0;
    }
    if (model->mTracks[m08].m04 != 0) {
        unsigned int res = ((atn::LH_Motion*)model->mTracks[m08].m04)->fn_804768B4();
        if (m30 != res || m04 == 0x58 || m12 != 0) {
            int found = 0;
            int ran = fn_8012133C(m20, &found);
            if (db::MotionCommandCommon::sInstance != 0 && ran == 0) {
                fn_8012133C((atn::MotionCommandData*)db::MotionCommandCommon::sInstance->mData, &found);
            }
            m30 = res;
            m12 = (found != 0);
        }
    }
    if (mChara->mType == 0 && lbl_8087EFE8 != 0) {
        lbl_8087EFE8->m34C8 = 1;
    }
    if (m28.mPtr != 0 && m2C != 0) {
        float z = m2C[2][3];
        float y = m2C[1][3];
        float x = m2C[0][3];
        atn::Vector3 pos;
        pos.x = x;
        pos.y = y;
        pos.z = z;
        m28.fn_800CB6E4(&pos);
    }
}

// inferred: helpers of the commands (names invented)
static inline atn::EffectManager* Effects_unk() {
    return lbl_8087F3C0;
}

static inline void PlayEfp_unk(atn::EffectManager* mgr, atn::EfpFile* efp, void* target, const atn::Vector3& offset,
                               const atn::Vector3& rot, float scale) {
    mgr->fn_8023A8B4(efp, target, 0, offset, rot, Color4f_unk(1.0f, 1.0f, 1.0f, 1.0f), -1, -1, 1, scale);
}

static inline bool IsSilent_unk(const CharaTask* chara) {
    return chara->mType == 1 || chara->mType == 4;
}

static inline atn::Vector3 NodePos_unk(MtxPtr m) {
    return atn::Vector3(m[0][3], m[1][3], m[2][3]);
}

static inline bool IsTurn_unk(const MotionCommand_unk* self) {
    return self->m04 == 0x58;
}

static inline atn::Vector3 Turned_unk(MtxPtr mtx, const atn::Vector3& v) {
    atn::Vector3 r = v;
    PSMTXMultVec(mtx, &r, &r);
    return r;
}

int MotionCommand_unk::fn_8012133C(atn::MotionCommandData* data, int* found) {
    if (data == 0 || data->mEntries.mSize == 0) {
        return 0;
    }
    atn::Model* model = mChara->GetModel_unk();
    if (model->mTracks[m08].m04 == 0) {
        return 0;
    }
    unsigned int res = ((atn::LH_Motion*)model->mTracks[m08].m04)->fn_804768B4();
    unsigned int hash = fn_800DC6B4(fn_80218218(m04));
    float frame = model->GetMotionFrame(m08);
    float length = model->fn_80097D7C(m08);
    float step = model->GetMotionSpeed(m08) * lbl_8087EFA8->GetFrameSpeed_unk();
    unsigned char loop = model->mTracks[m08].m18;
    if (IsTurn_unk(this)) {
        if (step < 0.0f) {
            step = atn::Abs_unk(step);
            frame -= step;
        }
        if (step <= 0.0001f) {
            return 0;
        }
    } else if (step <= 0.0f) {
        return 0;
    }
    int area = 0;
    int ruins = 0;
    if (lbl_8087F430 != 0 && lbl_8087F430->GetCurrentMap() != 0) {
        MapTask* info = lbl_8087F430->GetCurrentMap();
        switch (info->mType) {
        case 1:
            area = 1;
            break;
        case 2:
        case 3:
        case 4:
            area = 2;
            if (info->mId == 0x12) {
                ruins = 1;
            }
            break;
        }
    }
    int ran = 0;
    for (unsigned int i = 0; i < data->mEntries.mSize; i++) {
        atn::MotionCommandData::Command& entry = data->mEntries[i];
        if (entry.mByName == 0) {
            if (res != entry.m04) {
                continue;
            }
        } else if (hash != entry.m04) {
            continue;
        }
        *found = 1;
        if (entry.mArea != 0 && area != 0 && entry.mArea != area) {
            continue;
        }
        if (!(atn::Abs_unk(frame - entry.mFrame) < 1.1920929e-7f)) {
            if (frame < entry.mFrame && frame + step > entry.mFrame && (!loop || frame + step < length)) {
            } else if (frame >= 0.0f && frame - step < 0.0f &&
                       (length + (frame - step) < entry.mFrame || entry.mFrame < frame)) {
            } else {
                continue;
            }
        }
        switch (entry.mType) {
        case 0:
            ColliAttrManager::sInstance->fn_8018412C(data->mNames[entry.mIndex].mStr, mChara, entry.mUseNode,
                                                     entry.mNode, &entry.mOffset);
            ran = 1;
            break;
        case 1:
            fn_80232B7C(this, m04);
            if (entry.mUseNode != 0) {
                MtxPtr mtx = model->GetNodeMtx_unk(model->fn_800928B0(entry.mNode, 0));
                if (mtx != 0) {
                    Effects_unk()->fn_8023A680(&data->mEffects[entry.mIndex], -1, 5, mtx, &entry.mOffset, 0, 0, 0, -1, 1, entry.mScale);
                }
            } else {
                atn::Vector3 pos = mChara->mPos + entry.mOffset;
                atn::Vector3 rot = mChara->mRot;
                Effects_unk()->fn_8023A680(&data->mEffects[entry.mIndex], -1, 0, 0, &pos, &rot, 0, 0, -1, 1, entry.mScale);
            }
            ran = 1;
            break;
        case 2:
        case 3:
            if (entry.mType == 3 && m24 != 0) {
                break;
            }
            if (entry.mType == 3) {
                lbl_8087F3C0->mSystem.mLayer = 2;
            }
            if ((entry.mFlags & 1) == 1) {
                lbl_8087F3C0->mSystem.m78 = 1;
            } else if ((entry.mFlags & 2) == 2) {
                lbl_8087F3C0->mSystem.m78 = 1;
                lbl_8087F3C0->mSystem.m7C = 1;
            }
            fn_80232B7C(&data->mEfps[entry.mIndex], m04);
            if (entry.mUseNode != 0) {
                atn::Vector3 rot(0.0f, 0.0f, 0.0f);
                int part = GetPart_unk(entry.mNode);
                void* target;
                if (part == 0) {
                    target = (mChara->m648 != 0) ? &mChara->m648->mModel : 0;
                } else {
                    target = &mChara->mMotion;
                }
                if (target != 0) {
                    PlayEfp_unk(lbl_8087F3C0, &data->mEfps[entry.mIndex], target, entry.mOffset, rot, entry.mScale);
                }
            } else {
                Mtx mtx;
                PSMTXRotRad(mtx, 'y', mChara->mRot.y);
                atn::Vector3 pos = mChara->mPos + Turned_unk(mtx, entry.mOffset);
                atn::Vector3 rot = mChara->mRot;
                PlayEfp_unk(lbl_8087F3C0, &data->mEfps[entry.mIndex], 0, pos, rot, entry.mScale);
            }
            if ((entry.mFlags & 1) == 1) {
                lbl_8087F3C0->mSystem.m78 = 0;
            } else if ((entry.mFlags & 2) == 2) {
                lbl_8087F3C0->mSystem.m78 = 0;
                lbl_8087F3C0->mSystem.m7C = 0;
            }
            if (entry.mType == 3) {
                lbl_8087F3C0->mSystem.mLayer = 0;
                m24 = &data->mEfps[entry.mIndex];
            }
            ran = 1;
            break;
        case 4:
            if (m11 != 0) {
                float volume = 1.0f;
                if (mChara->m55C != 8) {
                    if (IsSilent_unk(mChara)) {
                        volume = 0.0f;
                    } else if (mChara->mType == 3 || (mChara->mType == 2 && mChara->mFlag22 != 1)) {
                        volume = 0.7f;
                    }
                }
                volume *= entry.mScale;
                if (volume > 0.1f && step <= 5.0f) {
                    int side = 1;
                    if (entry.mNode == sRightFoot) {
                        side = 2;
                    }
                    ColliAttrManager::sInstance->fn_80184548(data->mNames[entry.mIndex].mStr, mChara,
                                                             entry.mUseNode, entry.mNode, &entry.mOffset, side,
                                                             volume);
                }
            }
            ran = 1;
            break;
        case 5:
        case 6: {
            if (m11 == 0) {
                break;
            }
            if (entry.mType == 6 && m28.mPtr != 0) {
                break;
            }
            MtxPtr node = 0;
            atn::SoundRef sound;
            if (step <= 5.0f) {
                const char* name = data->mNames[entry.mIndex].mStr;
                if (ruins != 0 && 0x55 <= m04) {
                    if (m04 <= 0x5A) {
                        if (strncmp(name, "SE_ATTR100_L", 12) == 0) {
                            name = "SE_ATTR102_L";
                        } else if (strncmp(name, "SE_ATTR100_R", 12) == 0) {
                            name = "SE_ATTR102_R";
                        }
                    }
                }
                if (entry.mUseNode != 0) {
                    node = model->GetNodeMtx_unk(model->fn_800928B0(entry.mNode, 0));
                    if (node != 0) {
                        sound = fn_800C344C(name, &NodePos_unk(node), 0, -1, entry.mScale);
                    }
                } else {
                    Mtx mtx;
                    PSMTXRotRad(mtx, 'y', mChara->mRot.y);
                    atn::Vector3 ofs = entry.mOffset;
                    PSMTXMultVec(mtx, &ofs, &ofs);
                    sound = fn_800C344C(name, &(mChara->mPos + ofs), 0, -1, entry.mScale);
                }
            }
            if (entry.mFlags != 0) {
                sound.fn_800CB6B0(1, entry.mFlags);
            }
            if (entry.mType == 6) {
                m28 = sound;
                m2C = node;
            }
            ran = 1;
            break;
        }
        case 7: {
            GameTask* field = lbl_8087F430;
            if (field != 0) {
                int frames = entry.mOffset.z;
                SetShake_unk(field, field->mCamera.mShake.mFrame % 2, frames, entry.mOffset.x, entry.mOffset.y);
            }
            ran = 1;
            break;
        }
        }
    }
    return ran;
}

void MotionCommand_unk::fn_80121E14(int arg) {
    if (m24 != 0) {
        if (lbl_8087F3C0 != 0) {
            lbl_8087F3C0->fn_80239DAC(m24, m04, arg == 0);
        }
        m24 = 0;
    }
    if (m28.mPtr != 0) {
        m28.fn_800CB5C8(arg ? 0 : 15, 0);
        m2C = 0;
    }
}
