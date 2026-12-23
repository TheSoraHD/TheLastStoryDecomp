#include "game/NewCampPartsBase.h"
#include "atn/D2A_Data.h"
#include "atn/LH_Motion.h"
#include "game/NewCampTask.h"
#include "atn/Memory.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_TaskApi_unk.h"
#include "atn/D2A_TaskInstanceC.h"
#include "atn/D3Anime.h"
#include "atn/D3AnimeInstance.h"
#include "atn/Model_unk.h"
#include "atn/SoundRef.h"
#include "game/CharaStatus.h"
#include "game/MenuCommonTask.h"
#include "atn/RenderManager.h"
#include "atn/D2A_Manager.h"

extern "C" int strcmp(const char* a, const char* b);
extern "C" char* strstr(const char* s, const char* sub);
extern "C" void PSMTXScale(Mtx m, float x, float y, float z);
extern "C" unsigned int fn_800DC6B4(const char* s); // inferred: string hash
extern "C" atn::SoundRef fn_80117228(int id);        // inferred: plays a system sound effect
struct Pad_unk;
extern "C" Pad_unk* lbl_8087EF70;                       // inferred: pad
extern "C" int fn_800A55AC(void* pad, int port, int button); // inferred: button repeated
extern "C" void* fn_8021946C(int chara, int a, int b);
// debug menu (see game/CosEditBase.cpp)
CharaParam_unk fn_80134800(CharaStatus* status, int id, int kindA, int indexA, int itemA, int kindB, int indexB,
                           int itemB);



#define __MAX_unk(a, b) ((a) > (b) ? (a) : (b))
#define __MIN_unk(a, b) ((a) < (b) ? (a) : (b))

// inferred: the instance of a model, null-checked as NewCampPartsEntry_unk::GetInstance_unk (name invented)
inline atn::ModelInstance* InstanceOf_unk(NewCampPartsModel_unk* model) {
    return model == 0 ? 0 : static_cast<atn::ModelInstance*>(model);
}

// inferred: componentwise product (name invented)
inline atn::Vector3 MulSub_unk(const atn::Vector3& a, const atn::Vector3& c, const atn::Vector3& b) {
    atn::Vector3 r;
    r.x = (a.x - c.x) * b.x;
    r.y = (a.y - c.y) * b.y;
    r.z = (a.z - c.z) * b.z;
    return r;
}
inline atn::Vector3 Mul_unk(const atn::Vector3& a, const atn::Vector3& b) {
    return atn::Vector3(a.x * b.x, a.y * b.y, a.z * b.z);
}

// inferred: scale of the columns of a matrix (names invented)
static inline atn::Vector3 GetCol_unk(const atn::Matrix3x4& m, int i) {
    float z = m.m[2][i];
    float y = m.m[1][i];
    float x = m.m[0][i];
    return atn::Vector3(x, y, z);
}
inline atn::Vector3 GetScale_unk(const atn::Matrix3x4& m) {
    return atn::Vector3(GetCol_unk(m, 0).Length_unk(), GetCol_unk(m, 1).Length_unk(), GetCol_unk(m, 2).Length_unk());
}

// inferred: world matrix of the node `node` of the entry model (names invented)
inline atn::Matrix3x4 NodeWorld_unk(NewCampPartsEntry_unk* entry, const char* node) {
    atn::Matrix3x4 mtx(((atn::Model*)GetModelRes_unk(entry->mModel))->GetNodeMtx_unk(node));
    PSMTXConcat(entry->mModel->mMtx.m, mtx.m, mtx.m);
    return mtx;
}
// inferred: componentwise reciprocal (name invented)
inline atn::Vector3 Recip_unk(const atn::Vector3& v) {
    return atn::Vector3(1.0f / v.x, 1.0f / v.y, 1.0f / v.z);
}
static inline atn::Matrix3x4 ScaleMtx_unk(const atn::Vector3& v) {
    atn::Matrix3x4 m;
    PSMTXScale(m.m, v.x, v.y, v.z);
    return m;
}
// inferred: scale matrix by the reciprocal of `s`, removing the scale of a matrix (name invented)
inline atn::Matrix3x4 InvScaleMtx_unk(const atn::Vector3& s) {
    return ScaleMtx_unk(Recip_unk(s));
}
inline atn::Matrix3x4 MulScaleMtx_unk(const atn::Vector3& a) {
    return ScaleMtx_unk(a);
}
static inline atn::Matrix3x4 MulMtx_unk(const atn::Matrix3x4& a, const atn::Matrix3x4& b) {
    atn::Matrix3x4 m;
    PSMTXConcat(a.m, b.m, m.m);
    return m;
}

// inferred: world matrix of the node `node` of the entry model, identity without it (names invented)
inline atn::Matrix3x4 GetNodeWorld_unk(NewCampPartsEntry_unk* entry, const char* node) {
    atn::Matrix3x4 mtx;
    mtx.SetIdentity();
    atn::Model* model = (atn::Model*)GetModelData_unk(entry->mModel);
    if (model->GetNodeMtx_unk(node) != 0) {
        PSMTXConcat(entry->GetInstance_unk()->mMtx.m, model->GetNodeMtx_unk(node), mtx.m);
    }
    return mtx;
}

// inferred: creator of the base parts, removed by the linker; only its "" is left at the start of the
// string pool (the "" of fn_8050FB38/fn_8050FC04 is a separate "\0" right after it)
NewCampPartsBase* NewCampPartsBase::Create_unk(atn::Task* parent) {
    if (parent != 0) {
        return new ((MemoryTag)1, "", "", 0) NewCampPartsBase(parent);
    }
    return 0;
}

NewCampPartsBase::NewCampPartsBase(atn::Task* parent)
    : atn::Task(parent), m48(parent), m4C(0), m58(-1.0f), m64(0.0f, 0.0f, 0.0f), m70(0.0f, 0.0f, 0.0f), m7C(0),
      m80(0), m84(0), m88(0), m8C(0), m90(0), m94(1), m95(0), m96(0), mA4(0.0f, 0.0f, 0.0f), mB0(1.0f, 1.0f, 1.0f),
      mBC(1.0f, 1.0f, 1.0f), mC8(0.0f, 0.0f, 0.0f) {
    m50.Reset_unk(0);
    m54.Reset_unk(0);
}

NewCampPartsBase::~NewCampPartsBase() {}

// The empty name is the "\0" literal right after the "" of Create_unk
void NewCampPartsBase::fn_8050FB38(int count, NewCampPartsEntry_unk* entries, const NewCampPartsFile_unk* file,
                                   int load, int kind) {
    for (int i = 0; i < count; i++) {
        const NewCampPartsFile_unk* f = &file[i];
        NewCampPartsEntry_unk* e = &entries[i];
        if (strcmp(f->mAnime, "\0") == 0) {
            e->mAnime = 0;
        } else {
            e->m04 = kind;
            if (e->m04 == 1) {
                e->mAnime = (atn::D3Anime*)atn::D3AnimeInstance::Create(this, f->mAnime, load);
                e->mAnime->fn_800D246C(1);
            } else {
                e->mAnime = atn::D3Anime::Create(this, f->mAnime, load);
                e->mAnime->fn_800D246C(1);
            }
        }
    }
}

void NewCampPartsBase::fn_8050FC04(int count, NewCampPartsMotion_unk* motions,
                                   const NewCampPartsMotionFile_unk* file) {
    const char* path;
    for (int i = 0; i < count; i++) {
        const NewCampPartsMotionFile_unk* f = &file[i];
        NewCampPartsMotion_unk* m = &motions[i];
        path = f->mPath;
        if (strcmp(path, "\0") != 0) {
            m->mSlot.mMotion.fn_800A03E4(path);
            m->mHash = fn_800DC6B4(f->mNode);
        }
    }
}

void NewCampPartsBase::fn_8050FC88(int count, NewCampPartsEntry_unk* entries, int load) {
    for (int i = 0; i < count; i++) {
        NewCampPartsEntry_unk* e = &entries[i];
        if (e->m04 == 1) {
            atn::D3AnimeInstance* anime = (atn::D3AnimeInstance*)e->mAnime;
            if (anime != 0) {
                anime->Load(load);
            }
        } else {
            atn::D3Anime* anime = e->mAnime;
            if (anime != 0) {
                anime->Load(load);
            }
        }
    }
}

int NewCampPartsBase::fn_8050FD20() {
    return static_cast<NewCampTask*>(m48)->m11F0 == this;
}

void NewCampPartsBase::fn_8050FD38(NewCampScene_unk* scene, NewCampPartsEntry_unk* entries,
                                   const NewCampPartsFile_unk* file, int count, const char* name) {
    if (count > 0) {
        const NewCampPartsFile_unk* f;
        NewCampPartsEntry_unk* e;
        for (NewCampNode_unk* node = scene->mNodes; node != 0; node = node->mNext) {
            if (node->mType == 4) {
                f = file;
                e = entries;
                const char* nodeName = node->mName;
                for (int i = 0; i < count; i++) {
                    if (strstr(nodeName, name) != 0) {
                        fn_8050FE44(node, e, f);
                    }
                    f++;
                    e++;
                }
            }
        }
        for (int i = 0; i < count; i++) {
            if (entries->m04 == 1) {
                if (entries->mAnime != 0) {
                    entries->mAnime->fn_800D246C(0);
                }
            } else if (entries->mAnime != 0) {
                entries->mAnime->fn_800D246C(0);
            }
            entries->m3C = file->m08;
            entries++;
            file++;
        }
    }
}

// inferred: matrix of the node `name` of a model; the model is evaluated before the name (arguments
// right to left), as in the original
static inline MtxPtr NodeMtxOf_unk(const char* name, atn::Model* model) {
    return model->GetNodeMtx_unk(name);
}

void NewCampPartsBase::fn_8050FE44(NewCampNode_unk* node, NewCampPartsEntry_unk* entry,
                                   const NewCampPartsFile_unk* file) {
    for (int i = 0; i < node->mModelNum; i++) {
        NewCampPartsModel_unk* model = node->mModels[i];
        unsigned int hash = model->mHash;
        if (hash == fn_800DC6B4(file->mModel)) {
            entry->mModel = model;
            if (GetModelData_unk(entry->mModel) != 0 &&
                NodeMtxOf_unk("reference", (atn::Model*)GetModelData_unk(entry->mModel)) != 0) {
                atn::Matrix3x4 mtx(NodeMtxOf_unk("reference", (atn::Model*)GetModelData_unk(entry->mModel)));
                PSMTXConcat(entry->mModel->mMtx.m, mtx.m, mtx.m);
                if (entry->m04 == 1) {
                    atn::D3AnimeInstance* anime = (atn::D3AnimeInstance*)entry->mAnime;
                    if (anime != 0) {
                        anime->mPos = mtx.GetTrans_unk();
                    }
                } else {
                    atn::D3Anime* anime = entry->mAnime;
                    if (anime != 0) {
                        anime->mPos = mtx.GetTrans_unk();
                    }
                }
            }
            entry->mMtx = GetModel_unk(entry->mModel)->mMtx;
        }
    }
}

int NewCampPartsBase::vf0C() {
    int ret = 1;
    if (fn_800D3FA4() == 0) {
        ret = 0;
    }
    if (m5C.fn_80473F50() != 0) {
        ret = 0;
    }
    if (vf4C() != 0) {
        ret = 0;
    }
    return ret;
}

void NewCampPartsBase::vf10() {}

void NewCampPartsBase::vf54(NewCampPartsEntry_unk* entry, const char* node) {
    vf50(entry, GetModelData_unk(entry->mModel), node);
}

// NONMATCHING: 99.04% (logica revisada 2026-12-23) - float registers and load order of the offset product (MulSub_unk); the matrix product
// and the scale go through inlines (MulMtx_unk, MulScaleMtx_unk), the instance through InstanceOf_unk; the base
// position through a const& local gives the frame of the original (97.47 -> 99.04)
void NewCampPartsBase::vf50(NewCampPartsEntry_unk* entry, atn::ModelBase* model, const char* node) {
    if (entry != 0) {
        if (entry->GetInstance_unk() != 0) {
            atn::Matrix3x4 mtx(entry->GetInstance_unk()->mMtx);
            atn::Vector3 pos = mtx.GetTrans_unk();
            pos += mA4;
            const atn::Vector3& base = mC8;
            atn::Vector3 ofs = MulSub_unk(pos, base, mBC);
            pos = ofs + mC8;
            mtx.m[0][3] = 0.0f;
            mtx.m[1][3] = 0.0f;
            mtx.m[2][3] = 0.0f;
            mtx = MulMtx_unk(mtx, MulScaleMtx_unk(Mul_unk(mB0, mBC)));
            mtx.m[0][3] = pos.x;
            mtx.m[1][3] = pos.y;
            mtx.m[2][3] = pos.z;
            entry->GetInstance_unk()->fn_8009EE30(mtx);
        }
        if (entry->mModel != 0 && InstanceOf_unk(entry->mModel) != 0 && model != 0) {
            atn::Matrix3x4* view = &atn::RenderManager::instance_->mCamera.mView;
            atn::Vector3 pos = InstanceOf_unk(entry->mModel)->mMtx.GetTrans_unk();
            PSMTXMultVec(entry->mModel->mMtx.m, &pos, &pos);
            PSMTXMultVec(view->m, &pos, &pos);
            ((atn::Model*)model)->m98 = -pos.z;
            if (entry->mAnime != 0) {
                atn::Matrix3x4 mtx;
                mtx.SetIdentity();
                if (((atn::Model*)model)->GetNodeMtx_unk(node) != 0) {
                    mtx = *(atn::Matrix3x4*)((atn::Model*)model)->GetNodeMtx_unk(node);
                    PSMTXConcat(entry->mModel->mMtx.m, mtx.m, mtx.m);
                }
                if (entry->m04 == 1) {
                    ((atn::D3AnimeInstance*)entry->mAnime)->mPos = mtx.GetTrans_unk();
                } else {
                    entry->mAnime->mPos = mtx.GetTrans_unk();
                }
            }
        }
    }
}

void NewCampPartsBase::vf5C(NewCampPartsEntry_unk* entry) {
    if (entry->mAnime != 0 && entry->GetInstance_unk() != 0) {
        if (entry->m04 == 1) {
            ((atn::D3AnimeInstance*)entry->mAnime)->mScale = GetScale_unk(entry->GetInstance_unk()->mMtx);
        } else {
            entry->mAnime->mScale = GetScale_unk(entry->GetInstance_unk()->mMtx);
        }
    }
}

// inferred: rotation of the node `node` of the entry model, without its scale, given to the anime
void NewCampPartsBase::vf58(NewCampPartsEntry_unk* entry, const char* node) {
    if (entry->mModel != 0 && entry->mAnime != 0 && GetModelRes_unk(entry->mModel) != 0 &&
        ((atn::Model*)GetModelRes_unk(entry->mModel))->GetNodeMtx_unk(node) != 0) {
        atn::Matrix3x4 mtx(((atn::Model*)GetModelRes_unk(entry->mModel))->GetNodeMtx_unk(node));
        PSMTXConcat(entry->mModel->mMtx.m, mtx.m, mtx.m);
        mtx.m[0][3] = 0.0f;
        mtx.m[1][3] = 0.0f;
        mtx.m[2][3] = 0.0f;
        atn::Vector3 s = GetScale_unk(mtx);
        mtx = MulMtx_unk(mtx, InvScaleMtx_unk(s));
        if (entry->m04 == 1) {
            ((atn::D3AnimeInstance*)entry->mAnime)->mRot = mtx;
        } else {
            entry->mAnime->mRot = mtx;
        }
    }
}

// inferred: m = m * s through a local (the copy loads the product first); name invented
static inline void ConcatBy_unk(atn::Matrix3x4& m, const Mtx s) {
    atn::Matrix3x4 tmp;
    PSMTXConcat(m.m, s, tmp.m);
    m = tmp;
}
void NewCampPartsBase::vf60(NewCampPartsEntry_unk* entry, NewCampPartsMotion_unk* motion, unsigned int flags,
                            float step) {
    if (entry == 0 || InstanceOf_unk(entry->mModel) == 0) {
        return;
    }
    int play = 1;
    if (motion == 0 || motion->mSlot.mMotion.m08 == 0) {
        play = 0;
    }
    if (play != 0) {
        atn::Vector3 scale(1.0f, 1.0f, 1.0f);
        if (motion->mSlot.mMotion.m08 == 0) {
            return;
        }
        motion->mFrame += step;
        if (motion->mFrame >= motion->mSlot.mMotion.fn_800A08D4()) {
            motion->mFrame = motion->mSlot.mMotion.fn_800A08D4();
        }
        if (motion->mFrame <= 0.0f) {
            motion->mFrame = 0.0f;
        }
        motion->mSlot.mMotion.fn_800A0548(&motion->mPose, motion->mHash, motion->mWork, motion->mFrame);
        atn::Matrix3x4 mtx;
        mtx.SetIdentity();
        atn::Matrix3x4 q;
        atn::Matrix3x4 world;
        if ((flags & 2) == 2 && motion->mPose.m10.w != 0.0f) {
            PSMTXQuat(q.m, &motion->mPose.m10);
            mtx = q;
        }
        if ((flags & 4) == 4) {
            Mtx s;
            PSMTXScale(s, motion->mPose.mScale.x, motion->mPose.mScale.y, motion->mPose.mScale.z);
            ConcatBy_unk(mtx, s);
        }
        if ((flags & 1) == 1) {
            mtx.m[0][3] = motion->mPose.mPos.x;
            mtx.m[1][3] = motion->mPose.mPos.y;
            mtx.m[2][3] = motion->mPose.mPos.z;
        }
        PSMTXConcat(entry->mMtx.m, mtx.m, world.m);
        mtx = world;
        entry->GetInstance_unk()->fn_8009EE30(mtx);
        if (entry->mAnime != 0) {
            if (entry->m04 == 1) {
                ((atn::D3AnimeInstance*)entry->mAnime)->mScale = motion->mPose.mScale;
            } else {
                entry->mAnime->mScale = motion->mPose.mScale;
            }
        }
    } else {
        GetModel_unk(entry->mModel)->fn_8009EE30(entry->mMtx);
    }
}

// NONMATCHING: 99.5% - only the string pool (see fn_8050FB38)
void NewCampPartsBase::vf14() {
    if (m4C > 0) {
        for (int i = 0; i < m4C; i++) {
        vf58(&m50[i], "reference");
        vf54(&m50[i], "reference");
        }
    }
}

void NewCampPartsBase::fn_80510D64(int wrap, int se) {
    if (m84 > 0) {
        void* pad = lbl_8087EF70;
        int prev = m80;
        if (fn_800A55AC(pad, 0, 0x1A) != 0 || fn_800A55AC(pad, 0, 0) != 0) {
            if (--m80 < 0) {
                if (wrap != 0) {
                    m80 = m84 - 1;
                } else {
                    m80 = 0;
                }
            }
        } else if (fn_800A55AC(pad, 0, 0x19) != 0 || fn_800A55AC(pad, 0, 1) != 0) {
            m80++;
            if (m80 >= m84) {
                if (wrap != 0) {
                    m80 = 0;
                } else {
                    m80 = m84 - 1;
                }
            }
        }
        if (m80 != prev) {
            fn_80117228(se);
        }
    }
}

void NewCampPartsBase::fn_80510E94(int wrap, int se) {
    void* pad = lbl_8087EF70;
    int prev = m80;
    if (fn_800A55AC(pad, 0, 0x17) != 0 || fn_800A55AC(pad, 0, 2) != 0) {
        if (--m80 < 0) {
            if (wrap != 0) {
                m80 = m84 - 1;
            } else {
                m80 = 0;
            }
        }
    } else if (fn_800A55AC(pad, 0, 0x18) != 0 || fn_800A55AC(pad, 0, 3) != 0) {
        m80++;
        if (m80 >= m84) {
            if (wrap != 0) {
                m80 = 0;
            } else {
                m80 = m84 - 1;
            }
        }
    }
    if (m80 != prev) {
        fn_80117228(se);
    }
}

void NewCampPartsBase::fn_80510FB8(int wrap, int se) {
    void* pad = lbl_8087EF70;
    int prev = m80;
    if (fn_800A55AC(pad, 0, 0) != 0 || fn_800A55AC(pad, 0, 0x1A) != 0) {
        if (--m80 < 0) {
            if (wrap != 0) {
                m80 = m84 - 1;
            } else {
                m80 = 0;
            }
        }
    } else if (fn_800A55AC(pad, 0, 1) != 0 || fn_800A55AC(pad, 0, 0x19) != 0) {
        m80++;
        if (m80 >= m84) {
            if (wrap != 0) {
                m80 = 0;
            } else {
                m80 = m84 - 1;
            }
        }
    } else if (fn_800A55AC(pad, 0, 2) != 0 || fn_800A55AC(pad, 0, 0x17) != 0) {
        m80 -= m8C;
        if (m80 < 0) {
            if (wrap != 0) {
                m80 = prev % m8C + m8C * ((m84 - 1) / m8C);
            } else {
                m80 = prev;
            }
            if (m80 >= m84) {
                m80 = m84 - 1;
            }
        }
    } else if (fn_800A55AC(pad, 0, 3) != 0 || fn_800A55AC(pad, 0, 0x18) != 0) {
        m80 += m8C;
        if (m80 >= m84) {
            if (wrap != 0) {
                m80 = prev % m8C;
            } else {
                m80 = prev;
            }
            if (m80 >= m84) {
                m80 = m84 - 1;
            }
        }
    }
    m88 = m8C * (m80 / m8C);
    if (m80 != prev) {
        fn_80117228(se);
    }
}

void NewCampPartsBase::vf3C(int arg) {
    for (int i = 0; i < m4C; i++) {
        if (m50[i].mAnime != 0 && m50[i].m3C != 0) {
            m50[i].mAnime->mVisible = arg;
        }
    }
}

// inferred: vectors by value (a copy from a non-const vector stores z first)
void NewCampPartsBase::fn_80511258(NewCampPartsEntry_unk* entry, atn::D3Anime* anime, atn::Vector3 pos,
                                   atn::Vector3 scale, const char* node) {
    fn_80512474(entry, anime, atn::Vector3(pos), atn::Vector3(scale), node);
}

void NewCampPartsBase::fn_805112A8(NewCampPartsEntry_unk* entry, atn::D3AnimeInstance* anime,
                                   atn::Vector3 pos, atn::Vector3 scale, const char* node) {
    fn_80512028(entry, anime, atn::Vector3(pos), atn::Vector3(scale), node);
}

// NONMATCHING: 99.4% - only the string pool (see fn_8050FB38)
void NewCampPartsBase::vf40(atn::MindowsFolder* menu) {
    atn::MindowsFolder* group = menu->fn_8008937C(m98.c_str());
    group->fn_80087E9C("OffsetPos", &mA4, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    group->fn_80087E9C("OffsetScl", &mB0, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    group->fn_80087E9C("LocatorScl", &mBC, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    group->fn_80087E9C("BasePos", &mC8, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
}

void fn_80511668(atn::D2A_Common* element, atn::D2A_DrawColor* color, void* outlineColor);
void fn_80511704();
void fn_8051170C();

extern "C" void fn_805113E8(atn::D3Anime* anime, int visible, int loop, float frame, float speed) {
    if (anime != 0) {
        anime->fn_800D246C(0);
        anime->mVisible = visible;
        if (anime->GetTask() != 0) {
            atn::D2A_Task* task = (atn::D2A_Task*)anime->GetTask();
            task->mRepeat = loop;
            ((atn::D2A_Task*)anime->GetTask())->mSpeed = speed;
            ((atn::D2A_Task*)anime->GetTask())->mFrame = frame;
            // inferred: one task pointer per callback (GetTask() is called before each address is loaded)
            atn::D2A_Task* t0 = (atn::D2A_Task*)anime->GetTask();
            t0->mData.m9C = fn_80511668;
            atn::D2A_Task* t1 = (atn::D2A_Task*)anime->GetTask();
            t1->mData.mA0 = (void*)fn_80511704;
            atn::D2A_Task* t2 = (atn::D2A_Task*)anime->GetTask();
            t2->mData.mA4 = (int)fn_8051170C;
        }
    }
}

extern "C" void fn_805114D4(atn::D3AnimeInstance* anime, int visible, int loop, float frame, float speed) {
    typedef atn::D2A_TaskInstanceBase<32, 8> Inst;
    if (anime != 0) {
        anime->fn_800D246C(0);
        anime->mVisible = visible;
        if (anime->GetTask() != 0) {
            Inst* tl = (Inst*)anime->GetTask();
            tl->mLoop = loop != 0;
            ((Inst*)anime->GetTask())->mSpeed = speed;
            ((Inst*)anime->GetTask())->mFrame = frame;
            // inferred: one data pointer per callback (as in fn_805113E8)
            atn::D2A_Data* d0 = ((Inst*)anime->GetTask())->GetData();
            d0->m9C = fn_80511668;
            atn::D2A_Data* d1 = ((Inst*)anime->GetTask())->GetData();
            d1->mA0 = (void*)fn_80511704;
            atn::D2A_Data* d2 = ((Inst*)anime->GetTask())->GetData();
            d2->mA4 = (int)fn_8051170C;
        }
    }
}

extern "C" void fn_805115D0(atn::D2A_Task* task, int a, int loop, float frame, float speed) {
    if (task != 0) {
        task->fn_800D246C(0);
        task->mRepeat = loop;
        task->mSpeed = speed;
        task->mFrame = frame;
        task->mData.m9C = fn_80511668;
        task->mData.mA0 = (void*)fn_80511704;
        task->mData.mA4 = (int)fn_8051170C;
    }
}

// inferred: empty in this build (a log of the anime event?); the original calls it with bl
__declspec(noinline) void fn_80511664(int event) {}

void fn_80511668(atn::D2A_Common* element, atn::D2A_DrawColor* color, void* outlineColor) {
    fn_80511664(1);
    if (lbl_8087F138 != 0 && MenuCommonTask::sInstance != 0) {
        if (lbl_8087F138->mInstance != 0) {
            MenuCommonTask::sInstance->fn_804A71F0(lbl_8087F138->mInstance, element, color, outlineColor);
        } else if (lbl_8087F138->mCurrent != 0) {
            MenuCommonTask::sInstance->fn_804A660C(lbl_8087F138->mCurrent, element, color, outlineColor);
        }
    }
}

void fn_80511704() {
    fn_80511664(4);
}

void fn_8051170C() {
    fn_80511664(2);
}

void NewCampPartsBase::vf44() {
    for (int i = 0; i < m4C; i++) {
        if (GetModelData_unk(m50[i].mModel) != 0) {
            ((NewCampTask*)m48)->fn_80530D88(0, GetModelData_unk(m50[i].mModel));
        }
    }
}

// inferred: sets the value of a pane of the task (the value is computed before the name hash; name invented)
static inline void SetRate_unk(atn::D2A_Task* task, const char* name, float value) {
    task->mData.m10.fn_801FECE0(fn_800DC6B4(name), value);
}

// inferred: turns off the frame of the anime of every entry
void NewCampPartsBase::vf48() {
    float frameOn = 0.0f;
    for (int i = 0; i < m4C; i++) {
        NewCampPartsEntry_unk* entry = &m50[i];
        if (entry->m04 == 1) {
            atn::D3AnimeInstance* anime = (atn::D3AnimeInstance*)entry->mAnime;
            if (anime != 0 && anime->GetTask() != 0) {
                ((atn::D3AnimeInstance*)m50[i].mAnime)->GetTask()->SetValue0_unk("frameOn", frameOn);
            }
        } else {
            atn::D3Anime* anime = entry->mAnime;
            if (anime != 0 && anime->GetTask() != 0) {
                SetRate_unk((atn::D2A_Task*)m50[i].mAnime->GetTask(), "frameOn", frameOn);
            }
        }
    }
}

// inferred: places `task` at the "reference" node of the model of `entry` (fn_804A4EEC of the menu)
void NewCampPartsBase::fn_805118B4(atn::Task* task, const char* name, NewCampPartsEntry_unk* entry,
                                   const NewCampPartsPoint_unk& pos, int b) {
    atn::Matrix3x4 mtx(NodeMtxOf_unk("reference", (atn::Model*)GetModelRes_unk(entry->mModel)));
    PSMTXConcat(GetModel_unk(entry->mModel)->mMtx.m, mtx.m, mtx.m);
    MenuCommonTask::sInstance->fn_804A4EEC(task, name, mtx, b, pos.x, pos.y, pos.w, pos.h, pos.z);
}

// inferred: the same with fn_804A5160 of the menu
void NewCampPartsBase::fn_805119C8(atn::Task* task, const char* name, NewCampPartsEntry_unk* entry,
                                   const NewCampPartsPoint_unk& pos, int b) {
    atn::Matrix3x4 mtx(NodeMtxOf_unk("reference", (atn::Model*)GetModelRes_unk(entry->mModel)));
    PSMTXConcat(GetModel_unk(entry->mModel)->mMtx.m, mtx.m, mtx.m);
    MenuCommonTask::sInstance->fn_804A5160(task, name, mtx, b, pos.x, pos.y, pos.w, pos.h, pos.z);
}

// inferred: shows or hides a pane of the task through its value (name invented)
static inline void SetOn_unk(atn::D2A_Task* task, const char* name, void* on) {
    task->mData.m10.fn_801FECE0(fn_800DC6B4(name), on != 0);
}

extern "C" void fn_80511ADC(atn::D2A_Task* task, CharaStatus* status, int chara, int full) {
    if (task != 0) {
        CharaParam_unk p = fn_80134800(status, chara, 0, 0, 0, 0, 0, 0);
        float exp = status->m1A8.mExp / __MAX_unk(1.0f, (float)(status->m1A8.mExp + status->fn_8012B028()));
        if (p.m78 >= 99) {
            exp = 0.0f;
        }
        if (full != 0) {
            task->SetNumber_unk("nowHP", p.m84, 0);
            SetRate_unk(task, "hpRate", 1.0f);
        } else {
            task->SetNumber_unk("nowHP", (int)status->m04, 0);
            SetRate_unk(task, "hpRate", status->m04 / __MAX_unk(1.0f, (float)p.m84));
        }
        task->SetNumber_unk("nowLv", p.m78, 0);
        SetRate_unk(task, "expRate", exp);
        SetRate_unk(task, "tpRate", __MIN_unk(1.0f, __MAX_unk(0.0f, status->m228)));
        SetOn_unk(task, "tpOn", fn_8021946C(chara, status->mParamA.m78, 5));
    }
}

extern "C" void fn_80511D9C(atn::D2A_TaskInstanceBase<32, 8>* task, CharaStatus* status, int chara, int full) {
    if (task != 0) {
        CharaParam_unk p = fn_80134800(status, chara, 0, 0, 0, 0, 0, 0);
        float exp = status->m1A8.mExp / __MAX_unk(1.0f, (float)(status->m1A8.mExp + status->fn_8012B028()));
        if (p.m78 >= 99) {
            exp = 0.0f;
        }
        if (full != 0) {
            task->SetNumber_unk("nowHP", p.m84, 0);
            task->SetValue0_unk("hpRate", 1.0f);
        } else {
            task->SetNumber_unk("nowHP", (int)status->m04, 0);
            task->SetValue0_unk("hpRate", status->m04 / __MAX_unk(1.0f, (float)p.m84));
        }
        task->SetNumber_unk("nowLv", p.m78, 0);
        task->SetValue0_unk("expRate", exp);
        task->SetValue0_unk("tpRate", __MIN_unk(1.0f, __MAX_unk(0.0f, status->m228)));
        task->SetValue0_unk("tpOn", fn_8021946C(chara, status->mParamA.m78, 5) != 0);
    }
}

void NewCampPartsBase::vf34(int state) {
    m7C = state;
}

void NewCampPartsBase::vf2C() {}

void NewCampPartsBase::vf20() {}

// NONMATCHING: 92.60% (logica revisada 2026-12-23) - frame 0x40 bigger (one more matrix temporary) and the `entry->mModel` test
// branches the other way
void NewCampPartsBase::fn_80512028(NewCampPartsEntry_unk* entry, atn::D3AnimeInstance* anime,
                                   const atn::Vector3& pos, const atn::Vector3& scale, const char* node) {
    if (anime != 0) {
        if (entry->GetInstance_unk() != 0) {
            if (GetModelRes_unk(entry->mModel) != 0) {
                if (((atn::Model*)GetModelRes_unk(entry->mModel))->GetNodeMtx_unk(node) != 0) {
                    if (entry->mModel == 0) {
                        return;
                    }
                    anime->fn_800D246C(0);
                    anime->mFlags &= ~4;
                    {
                        atn::Matrix3x4 mtx = NodeWorld_unk(entry, node);
                        mtx.m[0][3] = 0.0f;
                        mtx.m[1][3] = 0.0f;
                        mtx.m[2][3] = 0.0f;
                        atn::Vector3 s = GetScale_unk(mtx);
                        mtx = MulMtx_unk(mtx, ScaleMtx_unk(atn::Vector3(1.0f / s.x, 1.0f / s.y, 1.0f / s.z)));
                        anime->mRot = mtx;
                    }
                    {
                        atn::Matrix3x4 mtx = NodeWorld_unk(entry, node);
                        anime->mPos = mtx.GetTrans_unk() + pos;
                    }
                    anime->mScale = Mul_unk(GetScale_unk(entry->GetInstance_unk()->mMtx), scale);
                }
            }
        }
    }
}

// NONMATCHING: 92.60% (logica revisada 2026-12-23) - see fn_80512028
void NewCampPartsBase::fn_80512474(NewCampPartsEntry_unk* entry, atn::D3Anime* anime, const atn::Vector3& pos,
                                   const atn::Vector3& scale, const char* node) {
    if (anime != 0) {
        if (entry->GetInstance_unk() != 0) {
            if (GetModelRes_unk(entry->mModel) != 0) {
                if (((atn::Model*)GetModelRes_unk(entry->mModel))->GetNodeMtx_unk(node) != 0) {
                    if (entry->mModel == 0) {
                        return;
                    }
                    anime->fn_800D246C(0);
                    anime->mFlags &= ~4;
                    {
                        atn::Matrix3x4 mtx = NodeWorld_unk(entry, node);
                        mtx.m[0][3] = 0.0f;
                        mtx.m[1][3] = 0.0f;
                        mtx.m[2][3] = 0.0f;
                        atn::Vector3 s = GetScale_unk(mtx);
                        mtx = MulMtx_unk(mtx, ScaleMtx_unk(atn::Vector3(1.0f / s.x, 1.0f / s.y, 1.0f / s.z)));
                        anime->mRot = mtx;
                    }
                    {
                        atn::Matrix3x4 mtx = NodeWorld_unk(entry, node);
                        anime->mPos = mtx.GetTrans_unk() + pos;
                    }
                    anime->mScale = Mul_unk(GetScale_unk(entry->GetInstance_unk()->mMtx), scale);
                }
            }
        }
    }
}
