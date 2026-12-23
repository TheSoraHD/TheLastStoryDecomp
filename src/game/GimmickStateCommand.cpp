// inferred: file boundaries from the command name table (0x80752040, used by fn_803EF590 and the debug
// menu 0x803F11F8) and the string pool 0x80752084 (used from 0x803EF780 to 0x803F1310); see
// docs/splits-auto-C.md. The file holds the motion commands of the gimmicks (GimmickCommonB0_unk) and
// GimmickStateCommand.

#include "atn/RenderSetting_unk.h"
#include "atn/SoundRef.h"
#include "atn/EffectManager.h"
#include "game/GimmickCommon.h"
#include "game/GameTask.h"
#include "atn/SoundManager.h"
#include "atn/EfpHandle_unk.h"
#include "atn/Memory.h"
#include "atn/ResLoader_unk.h"
#include "atn/static_string.h"
#include "macros.h"
#include "std/string_members.h"
#include "std/vector_string.h"
#include "game/MapTask.h"
#include "game/BattleTask.h"
#include "game/PlayerTask.h"
#include "game/CharaManager.h"
#include "std/vector_object_unk.h"

namespace std {

// inferred: push_back of elements with their own copy (std/vector_object_unk.h)
template <>
inline void vector<GimmickMotionCmd_unk>::__push_unk(size_type, const GimmickMotionCmd_unk& x) {
    __vec_object_unk<GimmickMotionCmd_unk>::__push_unk(*this, x);
}

} // namespace std

extern "C" int strcmp(const char* a, const char* b);
extern "C" int strncmp(const char* a, const char* b, unsigned long n);
extern "C" int atoi(const char* s);
extern "C" int sprintf(char* buf, const char* format, ...);
extern "C" int fn_802180A8(const char* name);         // inferred: motion id from its name
extern "C" const char* fn_8021823C(int id);           // inferred: motion name from its id
extern "C" float fn_800DC288(const char* s);          // inferred: string to float
extern "C" unsigned int fn_800DC6B4(const char* s);   // inferred: string hash
extern "C" bool fn_80216AFC(const char* id, int* type, int* map, int* point); // inferred: parses a map id
extern "C" GameTask* lbl_8087F430;
// inferred: accessor (weak copy 0x80121F00 kept from another file)
extern "C" inline GameTask* fn_80121F00() {
    return lbl_8087F430;
}
#include "math/Color4f_unk.h"
extern "C" atn::EffectManager* lbl_8087F3C0;
extern "C" void fn_80232B7C(const void* owner, int group); // inferred: sets the owner of the next effects
extern "C" int fn_805A38F0(const char* name, int a, int b); // inferred: the sound is ready
extern "C" atn::SoundRef fn_800C344C(const char* name, const void* pos, int arg2, int arg3, float volume);
extern "C" atn::SoundRef fn_800C31F4(const char* name, int arg2, int arg3, float volume);
extern "C" atn::RenderConfig* lbl_8087EFA8;
extern "C" CharaManager<PlayerTask>* lbl_8087F8A0;
extern "C" float PSVECMag(const atn::Vector3* v);
extern "C" void PSMTXRotRad(Mtx m, char axis, float rad);
extern "C" void PSMTXMultVec(const Mtx m, const atn::Vector3* src, atn::Vector3* dst);
// inferred: bullets
struct HitInfo_unk;
class BattleTask;
extern "C" BattleTask* lbl_8087F048; // inferred: the battle manager
extern "C" HitInfo_unk* fn_80219E6C(int id); // inferred: bullet data by id
// inferred: debug menu

// inferred: iterator over a std::vector (weak copies 0x803EFDB4, 0x803F05F0-0x803F0688; name invented)
template <class T>
struct VecIter_unk {
    VecIter_unk(T* const& p) : mPtr(p) {}
    T* operator->() const { return mPtr; }
    T& operator*() const { return *mPtr; }
    T* operator++(int) { return mPtr++; }
    T* mPtr;
};
// a function template out of the class: the original emits its copy before the members of the class templates
template <class T>
inline bool operator!=(const VecIter_unk<T>& it, T* const& p) {
    return it.mPtr != p;
}

// inferred: push_back of the command list as a member of a class template with its body inside: the original emits
// its copy (0x803EFE64) in order of first use, before Resize_unk; the one of std/vector.h is defined out of the
// class and goes behind all of them (name invented)
template <class T>
struct VecPush_unk {
    static void push_back(std::vector<T>& list, const T& x) {
        list.__push_unk(list.mSize, x);
    }
};

// inferred: names of the motion commands
static const char* const sCommandNames[] = {
    "EFF_PLAY", "EFP_PLAY", "EFP_LOOP", "SE_PLAY", "SE_LOOP", "CAM_SHAKE", "EXPLODE", 0,
};

// inferred: index of a command name, -1 if unknown
extern "C" int fn_803EF590(const char* name) {
    const char* const* p = sCommandNames;
    int i = 0;
    while (*p != 0) {
        if (strcmp(name, *p) == 0) {
            return i;
        }
        p++;
        i++;
    }
    return -1;
}

GimmickCommonB0_unk::GimmickCommonB0_unk() : mMotion(-1), mEnabled(1), mSoundOn(1) {}

GimmickCommonB0_unk::~GimmickCommonB0_unk() {
    fn_803F10AC(0);
}

// inferred: reads the motion commands ("MOTCMD motion frame command resource x y z scale node", with
// "IF map"/"ELSE"/"ENDIF" blocks) and loads their resources
// The original is over the inlining budget and calls every inline function out of line (weak copies
// 0x803EFCA8-0x803F069C follow it): the asserts of MapTask::GetMapType (game/MapTask.h) put it over (docs/auto-20261101d.md).
void GimmickCommonB0_unk::fn_803EF780(void* data, int size) {
    atn::CsvTab csv(data, size);
    std::vector<std::string> names;
    std::vector<GimmickMotionCmd_unk> cmds;
    int nEff = 0;
    int nEfp = 0;
    int nSe = 0;
    do {
        const char* field = csv.fn_8005B9CC();
        if (*field == ';') {
            continue;
        }
        if (strncmp(field, "MOTCMD", 6) == 0) {
            GimmickMotionCmd_unk cmd;
            cmd.mMotion = fn_802180A8(csv.fn_8005B9CC());
            cmd.mFrame = atoi(csv.fn_8005B9CC());
            cmd.mType = fn_803EF590(csv.fn_8005B9CC());
            if (cmd.mType == 0) {
                nEff++;
            } else if (cmd.mType == 1 || cmd.mType == 2) {
                nEfp++;
            } else if (cmd.mType == 3 || cmd.mType == 4 || cmd.mType == 6) {
                nSe++;
            }
            cmd.mIndex = cmds.size();
            names.push_back(std::string(csv.fn_8005B9CC()));
            cmd.mOffset.x = fn_800DC288(csv.fn_8005B9CC());
            cmd.mOffset.y = fn_800DC288(csv.fn_8005B9CC());
            cmd.mOffset.z = fn_800DC288(csv.fn_8005B9CC());
            cmd.mScale = fn_800DC288(csv.fn_8005B9CC());
            cmd.mNode = fn_800DC6B4(csv.fn_8005B9CC());
            VecPush_unk<GimmickMotionCmd_unk>::push_back(cmds, cmd);
        } else if (strcmp(field, "IF") == 0) {
            int type;
            int map;
            int point;
            if (fn_80216AFC(csv.fn_8005B9CC(), &type, &map, &point) && fn_80121F00() != 0 &&
                fn_80121F00()->GetCurrentMap() != 0) {
                MapTask* info = fn_80121F00()->GetCurrentMap();
                if (type != info->GetMapType() || map != info->GetMapId() || point != info->GetMapSubId()) {
                    while (csv.fn_8005BBF8() != 0) {
                        const char* s = csv.fn_8005B9CC();
                        if (*s == ';') {
                            continue;
                        }
                        if (strcmp(s, "ENDIF") == 0 || strcmp(s, "ELSE") == 0) {
                            break;
                        }
                    }
                }
            }
        } else if (strcmp(field, "ELSE") == 0) {
            while (csv.fn_8005BBF8() != 0) {
                const char* s = csv.fn_8005B9CC();
                if (*s == ';') {
                    continue;
                }
                if (strcmp(s, "ENDIF") == 0) {
                    break;
                }
            }
        }
    } while (csv.fn_8005BBF8() != 0);

    mCmds.Resize_unk(cmds.size(), 3, "MotionCommand");
    mEff.Resize_unk(nEff, 3, "MotionCommand");
    mEfp.Resize_unk(nEfp, 3, "MotionCommand");
    mSounds.Resize_unk(nSe, 3, "MotionCommand");
    mNames.Resize_unk(nSe, 3, "MotionCommand");
    int eff;
    int efp;
    int se;
    int n = 0;
    eff = 0;
    efp = 0;
    se = 0;
    for (VecIter_unk<GimmickMotionCmd_unk> it(cmds.begin()); it != cmds.end(); it++) {
        if (it->mType == 0) {
            mEff[eff].LoadRequest(names[it->mIndex].c_str());
            it->mIndex = eff;
            eff++;
        } else if (it->mType == 1 || it->mType == 2) {
            mEfp[efp].LoadRequest(names[it->mIndex].c_str());
            it->mIndex = efp;
            efp++;
        } else if (it->mType == 3 || it->mType == 4 || it->mType == 6) {
            mNames[se] = names[it->mIndex].c_str();
            it->mIndex = se;
            se++;
        }
        mCmds[n] = *it;
        n++;
    }
}

int GimmickCommonB0_unk::fn_803F06B0() {
    for (unsigned int i = 0; i < (unsigned int)mEff.mSize; i++) {
        if (mEff[i].IsLoading() != 0) {
            return 1;
        }
    }
    for (unsigned int i = 0; i < (unsigned int)mEfp.mSize; i++) {
        if (mEfp[i].IsLoading() != 0) {
            return 1;
        }
    }
    return 0;
}

// inferred: position of a node matrix (name invented; read through an inline for the register order)
static inline atn::Vector3 NodePos_unk(MtxPtr m) {
    return atn::Vector3(m[0][3], m[1][3], m[2][3]);
}

// inferred: starts a shake of the field camera; the frame keeps its parity (name invented)
static inline void StartShake_unk(int frames, float width, float height) {
    CameraShake_unk& shake = lbl_8087F430->mCamera.mShake;
    shake.mFrame %= 2;
    shake.mLength = frames;
    shake.mWidth = width;
    shake.mHeight = height;
}

// inferred: accessors and effect call of the command loop (names invented)
static inline atn::EffectManager* Effects_unk() {
    return lbl_8087F3C0;
}

static inline void PlayEfp_unk(atn::EffectManager* mgr, atn::EfpFile* efp, atn::Model* model, const atn::Vector3& offset,
                               const atn::Vector3& rot, float scale) {
    mgr->fn_8023A8B4(efp, model, 0, offset, rot, Color4f_unk(1.0f, 1.0f, 1.0f, 1.0f), -1, -1, 1, scale);
}

static inline unsigned char Loop_unk(const atn::Model* model) {
    return model->mTracks[0].m18;
}

static inline float FrameSpeed_unk() {
    return lbl_8087EFA8->m3A4;
}

// inferred: fires the commands of the current motion of the gimmick model
void GimmickCommonB0_unk::fn_803F0764(GimmickCommon* gimmick) {
    if (gimmick == 0 || gimmick->vf38() == 0) {
        return;
    }
    if (mEnabled == 0) {
        fn_803F10AC(1);
        return;
    }
    atn::Model* model = gimmick->vf38();
    int motion = model->mTracks[0].m00;
    float frame = model->mTracks[0].m08;
    float length = model->fn_80097D7C(0);
    float step = model->mTracks[0].m0C * FrameSpeed_unk();
    unsigned char loop = Loop_unk(model);
    if (step <= 0.0f) {
        return;
    }
    if (mMotion != motion) {
        fn_803F10AC(0);
        mMotion = motion;
    }
    for (unsigned int i = 0; i < (unsigned int)mCmds.mSize; i++) {
        GimmickMotionCmd_unk* cmd = &mCmds[i];
        if (cmd->mMotion != motion) {
            continue;
        }
        if (!((float)__fabs((float)cmd->mFrame - frame) < 1.1920929e-7f ||
              (frame < (float)cmd->mFrame && frame + step > (float)cmd->mFrame && (!loop || frame + step < length)) ||
              (frame >= 0.0f && frame - step < 0.0f &&
               (length + (frame - step) < (float)cmd->mFrame || (float)cmd->mFrame < frame)))) {
            continue;
        }
        switch (cmd->mType) {
        case 0: {
            MtxPtr node = model->GetNodeMtx_unk(model->fn_800928B0(cmd->mNode, 0));
            if (node != 0) {
                fn_80232B7C(this, motion);
                Effects_unk()->fn_8023A680(&mEff[cmd->mIndex], -1, 5, node, &cmd->mOffset, 0, 0, 0, -1, 1, cmd->mScale);
            } else {
                atn::Vector3 pos = gimmick->m6C + cmd->mOffset;
                atn::Vector3 rot = gimmick->m78;
                fn_80232B7C(this, motion);
                Effects_unk()->fn_8023A680(&mEff[cmd->mIndex], -1, 0, 0, &pos, &rot, 0, 0, -1, 1, cmd->mScale);
            }
            cmd->mDone = 1;
            break;
        }
        case 1:
        case 2:
            if (cmd->mType == 1 || cmd->mDone == 0) {
                atn::Vector3 rot(0.0f, 0.0f, 0.0f);
                if (cmd->mType == 2) {
                    lbl_8087F3C0->mSystem.mLayer = 1;
                }
                fn_80232B7C(this, motion);
                PlayEfp_unk(lbl_8087F3C0, &mEfp[cmd->mIndex], model, cmd->mOffset, rot, cmd->mScale);
                if (cmd->mType == 2) {
                    lbl_8087F3C0->mSystem.mLayer = 0;
                }
                cmd->mDone = 1;
            }
            break;
        case 3:
        case 4:
            if (mSoundOn != 0 && lbl_8087EFE8 != 0 && (cmd->mType == 3 || cmd->mDone == 0)) {
                atn::Vector3 pos = cmd->mOffset;
                Mtx mtx;
                PSMTXRotRad(mtx, 'y', gimmick->m78.y);
                PSMTXMultVec(mtx, &pos, &pos);
                MtxPtr node = model->GetNodeMtx_unk(model->fn_800928B0(cmd->mNode, 0));
                if (node != 0) {
                    pos += NodePos_unk(node);
                } else {
                    pos += gimmick->m6C;
                }
                if (fn_805A38F0(mNames[cmd->mIndex].mStr, 7, 0) != 0) {
                    lbl_8087EFE8->m34D0 = 7;
                    atn::SoundRef sound = fn_800C344C(mNames[cmd->mIndex].mStr, &pos, 0, -1, cmd->mScale);
                    lbl_8087EFE8->m34D0 = 0;
                    if (cmd->mType == 4) {
                        mSounds[cmd->mIndex] = sound;
                    }
                }
                cmd->mDone = 1;
            }
            break;
        case 5:
            if (lbl_8087F430 != 0 && lbl_8087F8A0 != 0) {
                atn::Vector3 pos = cmd->mOffset;
                Mtx mtx;
                PSMTXRotRad(mtx, 'y', gimmick->m78.y);
                PSMTXMultVec(mtx, &pos, &pos);
                MtxPtr node = model->GetNodeMtx_unk(model->fn_800928B0(cmd->mNode, 0));
                if (node != 0) {
                    pos += NodePos_unk(node);
                } else {
                    pos += gimmick->m6C;
                }
                atn::Vector3 camera = lbl_8087F8A0->mHead->mPos;
                int frames = cmd->mOffset.z;
                float dist = (pos - camera).Length_unk();
                float power;
                if (cmd->mScale > 0.0f) {
                    power = 1.0f - MIN(MAX(dist / cmd->mScale, 0.0f), 1.0f);
                } else {
                    power = 1.0f;
                }
                if (power > 0.0f) {
                    // inferred: shake of the field camera
                    StartShake_unk(frames, cmd->mOffset.x * power, cmd->mOffset.y * power);
                }
                cmd->mDone = 1;
            }
            break;
        case 6: {
            atn::Vector3 pos = cmd->mOffset;
            Mtx mtx;
            PSMTXRotRad(mtx, 'y', gimmick->m78.y);
            PSMTXMultVec(mtx, &pos, &pos);
            MtxPtr node = model->GetNodeMtx_unk(model->fn_800928B0(cmd->mNode, 0));
            if (node != 0) {
                pos += NodePos_unk(node);
            } else {
                pos += gimmick->m6C;
            }
            int id = atoi(mNames[cmd->mIndex].mStr);
            BattleTask* mgr = lbl_8087F048;
            if (mgr != 0 && id > 0) {
                mgr->fn_800FAB80(0, fn_80219E6C(id), mgr->fn_800F8548(), &pos, &gimmick->m78, 0, 30, -1, -1,
                            cmd->mScale, 1.0f);
            }
            cmd->mDone = 1;
            break;
        }
        }
    }
}

void GimmickCommonB0_unk::fn_803F10AC(int arg) {
    if (arg != 0) {
        if ((mEff.mSize != 0 || mEfp.mSize != 0) && lbl_8087F3C0 != 0) {
            lbl_8087F3C0->fn_80239DAC(this, mMotion, 0);
        }
        for (unsigned int i = 0; i < (unsigned int)mSounds.mSize; i++) {
            mSounds[i].fn_800CB5C8(0, 0);
        }
    } else {
        if ((mEff.mSize != 0 || mEfp.mSize != 0) && lbl_8087F3C0 != 0) {
            lbl_8087F3C0->fn_80239DAC(this, mMotion, 1);
        }
        for (unsigned int i = 0; i < (unsigned int)mSounds.mSize; i++) {
            mSounds[i].fn_800CB5C8(15, 0);
        }
    }
    for (unsigned int i = 0; i < (unsigned int)mCmds.mSize; i++) {
        mCmds[i].mDone = 0;
    }
    mMotion = -1;
}

// inferred: debug menu of the commands
void GimmickCommonB0_unk::fn_803F11F8(atn::MindowsFolder* menu) {
    atn::MindowsFolder* group = menu->fn_8008937C("Motcmd");
    for (unsigned int i = 0; i < (unsigned int)mCmds.mSize; i++) {
        GimmickMotionCmd_unk* cmd = &mCmds[i];
        char name[0x100];
        // inferred: the pool has a second zero after "%s %s" (offset 0x44), as if the literal ended in \0
        sprintf(name, "%s %s\0", fn_8021823C(cmd->mMotion), sCommandNames[cmd->mType]);
        atn::MindowsFolder* sub = group->fn_8008937C(name);
        sub->fn_800874C8("Frame", &cmd->mFrame, 0, 9999, 1, 0, 0);
        sub->fn_80087E9C("Offset", &cmd->mOffset, -9999.0f, 9999.0f, 1.0f, 0, 0);
        sub->fn_8008771C("Scale", &cmd->mScale, 0.0f, 9999.0f, 0.5f, 0, 0);
    }
}

// inferred: creates the state command task of a gimmick
GimmickStateCommand* GimmickStateCommand::fn_803F1310(GimmickCommon* gimmick) {
    if (gimmick != 0) {
        return new ((MemoryTag)0xC, "", "", 0) GimmickStateCommand(gimmick);
    }
    return 0;
}

inline GimmickStateCommand::GimmickStateCommand(GimmickCommon* gimmick)
    : atn::Task(gimmick), mGimmick(gimmick), mState(0), m50(1), m54(1), m58(0) {}

GimmickStateCommand::~GimmickStateCommand() {
    fn_803F1A38(0);
}

// inferred: starts the sounds of the gimmick sound table when the state changes
// inferred: accessors of the state command (names invented; read through inlines for the register order)
static inline int IdOf_unk(const GimmickCommon* gimmick) {
    return gimmick->mId;
}

static inline const gmk::SeTable* SeTableAt_unk(const atn::SimpleVector<gmk::SeTable>& tables, unsigned int i) {
    return &tables.mData[i];
}

void GimmickStateCommand::vf10() {
    if (m58 > 0) {
        m58--;
        mState = mGimmick->m54;
    } else {
        int state;
        int prev = mState;
        state = mGimmick->m54;
        int i;
        if (prev != state) {
            fn_803F1A38(0);
            GimmickManager* mgr = GimmickManager::instance_;
            for (i = 0; i < mgr->mSeTables.mSize; i++) {
                const gmk::SeTable* table = SeTableAt_unk(mgr->mSeTables, i);
                if (table->mId == IdOf_unk(mGimmick) && table->m08 == state && (table->m04 == 0 || table->m04 == prev)) {
                    if (mEntries.size() < 16) {
                        Entry_unk entry;
                        entry.mTable = table;
                        mEntries.push_back(entry);
                    }
                }
            }
            mState = state;
        }
    }
    if (m50 == 0) {
        fn_803F1A38(1);
        return;
    }
    const gmk::SeTable* table;
    for (Entry_unk* it = &mEntries.mData[0]; it != &mEntries.mData[mEntries.mSize]; it++) {
        if (it->mDone != 0) {
            continue;
        }
        table = it->mTable;
        if (table != 0 && table->m08 != mState) {
            continue;
        }
        if (m54 != 0 && lbl_8087EFE8 != 0 && table != 0 && table->m0C <= it->mFrame) {
            atn::SoundRef sound;
            if (fn_805A38F0(table->mName.mStr, 7, 0) != 0) {
                Entry_unk* end = &mEntries.mData[mEntries.mSize];
                for (Entry_unk* o = &mEntries.mData[0]; o != end; o++) {
                    if (it != o && (o->mTable->mFlags & 0x20) == 0x20) {
                        sound = o->mSound;
                        o->mSound.Reset();
                        break;
                    }
                }
                if (sound.mPtr == 0) {
                    for (Entry_unk* o = &mEntries.mData[0]; o != &mEntries.mData[mEntries.mSize]; o++) {
                        if ((o->mTable->mFlags & 2) == 2) {
                            o->mSound.fn_800CB5C8(15, 0);
                        }
                    }
                    lbl_8087EFE8->m34D0 = 7;
                    if ((table->mFlags & 1) != 1) {
                        atn::Vector3 pos = table->mPos;
                        Mtx mtx;
                        PSMTXRotRad(mtx, 'y', mGimmick->m78.y);
                        PSMTXMultVec(mtx, &pos, &pos);
                        MtxPtr node = 0;
                        if (mGimmick->vf38() != 0) {
                            node = mGimmick->vf38()->GetNodeMtxByHash_unk(table->mHash);
                        }
                        if (node != 0) {
                            pos += NodePos_unk(node);
                        } else {
                            pos += mGimmick->m6C;
                        }
                        sound = fn_800C344C(table->mName.mStr, &pos, 0, -1, table->mVolume);
                        if (table->m48 != 0) {
                            sound.fn_800CB6B0(1, (unsigned int)table->m48);
                        }
                    } else {
                        sound = fn_800C31F4(table->mName.mStr, 0, -1, table->mVolume);
                    }
                }
                if ((table->mFlags & 4) == 4) {
                    sound.fn_800CB518(30);
                }
                if ((table->mFlags & 8) == 8) {
                    sound.fn_800CB688(2.0f, 0xF0);
                }
                if ((table->mFlags & 0x10) == 0x10) {
                    sound.fn_800CB688(0.5f, 0xF0);
                }
                lbl_8087EFE8->m34D0 = 0;
            }
            if ((table->mFlags & 2) == 2) {
                it->mSound = sound;
            }
            it->mDone = 1;
        }
        it->mFrame++;
    }
}

// inferred: removes element i of a fixed array (as in game/MapManager.cpp; name invented)
template <class T, int N>
inline void Erase_unk(atn::FixedArray_unk<T, N>& a, int i) {
    for (; i < a.mSize - 1; i++) {
        a.mData[i] = a.mData[i + 1];
    }
    a.mSize = a.mSize - 1;
}

void GimmickStateCommand::fn_803F1A38(int arg) {
    if (arg != 0) {
        for (Entry_unk* it = &mEntries.mData[0]; it != &mEntries.mData[mEntries.mSize]; it++) {
            it->mSound.fn_800CB5C8(0, 0);
        }
        mEntries.mSize = 0;
    } else {
        Entry_unk* it = &mEntries.mData[0];
        while (it != &mEntries.mData[mEntries.mSize]) {
            if ((it->mTable->mFlags & 0x20) != 0x20 || it->mSound.mPtr == 0) {
                it->mSound.fn_800CB5C8(15, 0);
                Erase_unk(mEntries, it - &mEntries.mData[0]);
                for (Entry_unk* p = it; p != &mEntries.mData[mEntries.mSize]; p++) {
                    if (p->mSound.mPtr != 0) {
                        p->mSound.mPtr->mRefCount--;
                    }
                }
            } else {
                it++;
            }
        }
    }
    mState = 0;
}
