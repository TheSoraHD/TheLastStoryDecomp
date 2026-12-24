#include "game/SkillEffectManager.h"
#include "atn/SoundRef.h"
#include "db/BulletParam_unk.h"
#include "atn/ColliManager_unk.h"
#include "game/CharaTask.h"
#include "game/MapManager.h"
#include "game/GameTask.h"
#include "game/MapTask.h"
#include "gmk/Lemon.h"
#include "atn/EffectManager.h"
#include "math/VecAssign_unk.h"

// Methods of SkillEffect (class name from the RTTI of the boost::bind in gmk::HealPoint and TacView;
// file name inferred). A file of its own: its float pool
// (0x80888178-0x808881C0) repeats 0.0f, which SkillEffectManager.cpp also uses (0x808881FC).

extern "C" atn::EffectManager* lbl_8087F3C0;
extern "C" void fn_80232B7C(const void* owner, int group); // inferred: names the next effect of `owner`
extern "C" atn::EfpFile* fn_800EFC64(int id);     // inferred: efp of a skill (game/BattleEfp_unk.cpp)
extern "C" atn::Vector3 lbl_807C7030;             // inferred: zero vector
extern "C" HitInfo_unk* fn_80219E6C(int id); // inferred: skill data by id
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" const char* fn_800EFE3C(int id); // inferred: start sound of a skill effect
extern "C" const char* fn_800EFEA0(int id); // inferred: loop sound of a skill effect
extern "C" atn::SoundRef fn_800C344C(const char* name, const void* pos, int arg2, int arg3, float volume);
struct ColliManager_unk;
extern "C" ColliManager_unk* lbl_8087EE98; // inferred: collision world
extern "C" int fn_8059A298(atn::Vector3* pos, atn::Vector3* rot, int arg); // inferred: places a ground effect
extern "C" float PSVECSquareMag(const atn::Vector3* v);
extern "C" float PSVECDotProduct(const atn::Vector3* a, const atn::Vector3* b);
extern "C" double cos(double x);
extern "C" GameTask* lbl_8087F430; // inferred: field task

// inferred: rotation of the effect matrix, mtx = mtx * rot_z * rot_y * rot_x (as Matrix3x4::RotateZYX_unk of
// math/Vec.h, in three inline levels: the local matrices of the product go above the temporaries of the
// three axis rotations, which keep their order, as in the original); names invented
static inline void RotateAxesZYX_unk(atn::Matrix3x4& m, const atn::Vector3& rot) {
    if (0.0f != rot.z) {
        atn::Matrix3x4::RotateAxis_unk(m, 'z', rot.z);
    }
    if (0.0f != rot.y) {
        atn::Matrix3x4::RotateAxis_unk(m, 'y', rot.y);
    }
    if (0.0f != rot.x) {
        atn::Matrix3x4::RotateAxis_unk(m, 'x', rot.x);
    }
}
static inline void MulRotateZYX_unk(atn::Matrix3x4& mtx, const atn::Vector3& rot) {
    atn::Matrix3x4 t;
    atn::Matrix3x4 m;
    atn::Matrix3x4* p = &m;
    p->SetIdentity();
    RotateAxesZYX_unk(*p, rot);
    PSMTXConcat(mtx.m, p->m, t.m);
    mtx = t;
}
static inline void RotateEffectMtx_unk(atn::Matrix3x4& mtx, const atn::Vector3& rot) {
    MulRotateZYX_unk(mtx, rot);
}

SkillEffect::SkillEffect() : m00(3), m04(0), m08(0), m10(0.0f, 0.0f, 0.0f), m1C(0.0f, 0.0f, 0.0f), m28(1.0f), m60(0),
      m7C(0) {
    m13C = 0;
}

SkillEffect::~SkillEffect() {}

void SkillEffect::fn_805989A4(HitInfo_unk* skill, CharaTask* user, CharaTask* target, const atn::Vector3* pos,
                              const atn::Vector3* rot, boost::function<void(SkillEffect*)> callback, float rate) {
    if (skill == 0) {
        return;
    }
    m00 = 0;
    m04 = skill;
    m08 = user;
    if (user != 0) {
        user->fn_8017639C(this);
    }
    m0C = target;
    m5C = m04->m58;
    m28 = rate;
    m60 = 0;
    mCallback = callback;
    m7C = 0;
    m13C = 0;
    char kind = m04->m02;
    if (kind == 0) {
        m10 = m0C->mPos;
        m1C = m0C->mRot;
    } else if (kind == 4) {
        m10 = m08->mPos;
        m1C = m08->mRot;
    } else if (kind == 3) {
        m10 = *pos;
        m1C = *rot;
    } else {
        m10 = *pos;
        m1C = *rot;
    }
    atn::Matrix3x4* mtx = &m2C;
    mtx->SetIdentity();
    RotateEffectMtx_unk(*mtx, m1C);
    m2C.fn_801479E4(m10);
    m80 = *(BulletParam_unk*)skill;
    if (m04->fn_8021A960() || m04->fn_8021A984()) {
        m80.m5C = ((BulletParam_unk*)m04)->m5C;
        for (int i = 0; i < 4; i++) {
            int v = m80.m98[i];
            if (v > 0) {
                m80.m98[i] = -(v < 5 ? v : 5);
            } else {
                m80.m98[i] = -(v > -5 ? v : -5);
            }
        }
        if (m80.mKind == 5) {
            m80.mKind = 4;
            BulletParam_unk* data = (BulletParam_unk*)fn_80219E6C(0x694);
            if (data != 0) {
                m80.mId = data->mId;
                m80.mName = data->mName;
                m80.mText = data->mText;
                m80.m64 = data->m64;
                m80.m6C = data->m6C;
                m80.m70 = data->m70;
                m80.m02 = data->m02;
                m80.m90 = data->m90;
                m80.m94 = data->m94;
                m80.mAC = data->mAC & ~0x20;
                memcpy(m80.m74, data->m74, sizeof(m80.m74));
            }
        } else if (m80.mKind == 4) {
            m80.mKind = 5;
            BulletParam_unk* data = (BulletParam_unk*)fn_80219E6C(0x7EC);
            BulletParam_unk* name = (BulletParam_unk*)fn_80219E6C(0x4EF8);
            if (data != 0 && name != 0) {
                m80.mId = name->mId;
                m80.mName = name->mName;
                m80.mText = name->mText;
                m80.m64 = data->m64;
                m80.m6C = data->m6C;
                m80.m70 = data->m70;
                m80.m02 = data->m02;
                m80.m90 = data->m90;
                m80.m94 = data->m94;
                m80.mAC = data->mAC;
                memcpy(m80.m74, data->m74, sizeof(m80.m74));
                if ((skill->mAC & 0x20) == 0x20) {
                    m80.m58 = data->m58;
                    m80.m5C = data->m5C;
                }
            }
        }
    }
    if ((skill->mAC & 0x800000) == 0x800000) {
        lbl_8087F9E8->fn_8059D3B0(m08);
    }
}

void SkillEffect::fn_805991E0() {
    if (mCallback) {
        mCallback(this);
    }
    lbl_8087F3C0->fn_80239DAC(this, m04->mId, 1);
    m64.fn_800CB5C8(30, 0);
    fn_8059A1FC(0);
    m00 = 3;
    if (m08 != 0) {
        m08->fn_801763E0(this);
        if (m04->mId == 6004) {
            m08->fn_80178864(m04, m08);
        }
    }
    m08 = 0;
    m0C = 0;
    m04 = 0;
    m60 = 0;
    mCallback.clear();
}

// inferred: start of the effect of the skill on its target or at its own place, and test of the floor under it
// (levels of inline from the stack slots of the original; names invented)
static inline void Play_unk(atn::EffectManager* mgr, atn::EfpFile* efp, void* model, const atn::Vector3& pos,
                                  const atn::Vector3& rot, const MapColor_unk& light, float scale) {
    mgr->fn_8023A8B4(efp, model, 0, pos, rot, light, -1, -1, 1, scale);
}
static inline void PlayOn_unk(SkillEffect* self, atn::EfpFile* efp, float scale) {
    MapColor_unk light = MapManager::instance_->fn_80491D50(atn::Sphere(self->m0C->mPos, 10.0f));
    fn_80232B7C(self, self->m04->mId);
    Play_unk(lbl_8087F3C0, efp, self->m0C->GetModel_unk(), lbl_807C7030, lbl_807C7030, light, scale);
}
static inline void PlayAt_unk(SkillEffect* self, atn::EfpFile* efp, float scale) {
    MapColor_unk light = MapManager::instance_->fn_80491DF8(atn::Sphere(self->m10, 10.0f));
    fn_80232B7C(self, self->m04->mId);
    Play_unk(lbl_8087F3C0, efp, 0, self->m10, self->m1C, light, scale);
}

static inline bool IsBlocked_unk(SkillEffect* self) {
    return !fn_8059A298(&self->m10, &self->m1C, (char)self->m04->m02 == 5);
}
static inline int HitDown_unk(const atn::Vector3& from, const atn::Vector3& to) {
    return lbl_8087EE98->fn_8004ECC0(0, &from, &to, 0x80000000, 0, 0);
}
static inline int IsFloorUnder_unk(const atn::Vector3& pos) {
    return HitDown_unk(pos + atn::Vector3(0.0f, 10.0f, 0.0f), pos + atn::Vector3(0.0f, -12.0f, 0.0f));
}
static inline int IsOnGround_unk(SkillEffect* self) {
    return IsFloorUnder_unk(self->m10);
}
void SkillEffect::fn_80599454(int pause) {
    if (m00 == 0) {
        m00 = 1;
        atn::EfpFile* efp = fn_800EFC64(m04->mB0);
        float scale = fn_80599FB4(1);
        switch ((char)m04->m02) {
        case 0:
        case 1:
        case 2:
        case 6:
        case 8:
        case 9:
            if (efp != 0) {
                PlayOn_unk(this, efp, scale);
            }
            break;
        case 4:
            if (efp != 0) {
                PlayOn_unk(this, efp, scale);
            }
            break;
        case 3:
        case 5:
            if (IsBlocked_unk(this)) {
                fn_805991E0();
                return;
            }
            if (efp != 0) {
                PlayAt_unk(this, efp, scale);
            }
            break;
        case 7:
            break;
        }
        const char* loop;
        const char* start;
        start = fn_800EFE3C(m04->mB0);
        loop = fn_800EFEA0(m04->mB0);
        fn_800C344C(start, &m10, 0, -1, 1.0f);
        m64 = fn_800C344C(loop, &m10, 0, -1, 1.0f);
    } else if (m00 == 1) {
        if (pause == 0) {
            int life = m04->m5C;
            if (m13C) {
                life = m80.m5C;
            }
            if (life >= 0) {
                if (m60 >= life) {
                    m00 = 2;
                } else {
                    m60++;
                }
            }
            if (m04->mId == 6004 || m04->mId == 6047) {
                if (m08 != 0 && (m08->mFlags & 4) == 4) {
                    m00 = 2;
                }
                if (m0C != 0 && (m0C->mFlags & 4) == 4) {
                    m00 = 2;
                }
            } else {
                if (m08 != 0 && !m08->CanAct_unk()) {
                    m00 = 2;
                }
                if (m0C != 0 && !m0C->CanAct_unk()) {
                    m00 = 2;
                }
            }
            char kind = m04->m02;
            if (kind == 5 || kind == 3) {
                if (!IsOnGround_unk(this)) {
                    m00 = 2;
                }
            }
            if (m0C != 0 && (char)m04->m02 == 0) {
                m10 = m0C->mPos;
                m1C = m0C->mRot;
                m64.fn_800CB6E4(&m10);
            }
            if (m08 != 0 && (int)m04->m02 == 4) {
                m10 = m08->mPos;
                m1C = m08->mRot;
                m64.fn_800CB6E4(&m10);
            }
        }
    } else if (m00 == 2) {
        fn_805991E0();
        return;
    }
    atn::Matrix3x4* mtx = &m2C;
    mtx->SetIdentity();
    RotateEffectMtx_unk(*mtx, m1C);
    m2C.fn_801479E4(m10);
}

void SkillEffect::fn_80599C6C() {
    if (!IsActive_unk()) {
        return;
    }
}

// inferred: test of the target kind of the skill (0 its owner, 1-2 its side, 3-4 the other side), shared by fn_80599C90
// and fn_80599D60, which read the owner and the kind in different orders (name invented)
static inline int IsTargetKind_unk(CharaTask* chara, CharaTask* owner, int kind) {
    if (kind == 0) {
        if (chara != owner) {
            return 0;
        }
    } else if (kind >= 1 && kind <= 2) {
        if (!chara->fn_8016F3D0(owner, 0)) {
            return 0;
        }
    } else if (kind >= 3 && kind <= 4) {
        if (chara->fn_8016F3D0(owner, 1)) {
            return 0;
        }
    }
    return 1;
}

int SkillEffect::fn_80599C90(CharaTask* chara) {
    CharaTask* owner = m08;
    int kind = GetHit_unk()->m64;
    return IsTargetKind_unk(chara, owner, kind);
}

int SkillEffect::fn_80599D60(CharaTask* chara, int check) {
    if (m00 != 1) {
        return 0;
    }
    if (check) {
        int kind = GetHit_unk()->m64;
        if (!IsTargetKind_unk(chara, m08, kind)) {
            return 0;
        }
    }
    CharaTask* owner = m08;
    HitInfo_unk* hit = m04;
    if (fn_8059A264()) {
        hit = GetOwnHit_unk();
    }
    if ((hit->mAC & 0x100000) == 0x100000) {
        CharaStatus* status = &owner->mStatus;
        if (status->IsState_unk(0x20) || status->IsState_unk(0x10) || status->IsState_unk(0x40) ||
            status->IsState_unk(0x80) || status->IsState_unk(0x100) || status->IsState_unk(0x4000) ||
            status->IsState_unk(0x10000)) {
            return 0;
        }
    }
    if ((unsigned char)(hit->m02 - 3) <= 2 || (char)hit->m02 == 0) {
        atn::Vector3 d = chara->mPos - m10;
        float r = m5C * m28;
        if (PSVECSquareMag(&d) <= r * r) {
            return 1;
        }
    }
    return 0;
}

// inferred: the product on the scale itself (scale *= m28) keeps the scale in f1, as the original
float SkillEffect::fn_80599FB4(int keep) {
    float scale = 1.0f;
    if (!keep || (15.0f <= m5C && m5C <= 150.0f)) {
        scale = m5C / 15.0f;
    }
    scale *= m28;
    return scale;
}

void SkillEffect::fn_80599FFC(const atn::Vector3* pos) {
    if (m04 == 0) {
        return;
    }
    atn::EfpFile* efp = fn_800EFC64(m04->mB0);
    if (efp == 0) {
        return;
    }
    fn_80232B7C(this, m04->mId);
    lbl_8087F3C0->fn_8023A8B4(efp, 0, 0, *pos, lbl_807C7030, MapColor_unk(1.0f, 1.0f, 1.0f, 1.0f), -1, -1, 1, 1.0f);
}

void SkillEffect::fn_8059A0B4(atn::EffFile* eff) {
    if (m7C) {
        return;
    }
    lbl_8087F3C0->mSystem.mReplaying = 1;
    lbl_8087F3C0->mSystem.mLayer = 5;
    if (!lbl_8087F3C0->fn_80239D58(&m2C, 1)) {
        atn::Vector3 offset(0.0f, 5.0f, 0.0f);
        atn::Sphere sphere;
        sphere.mCenter = m2C.GetTrans_unk();
        sphere.mRadius = 2.0f;
        MapColor_unk light = MapManager::instance_->fn_80491DF8(sphere);
        fn_80232B7C(&m2C, 1);
        lbl_8087F3C0->fn_8023A680(eff, -1, 5, (atn::Model*)&m2C, &offset, 0, &light, 0, -1, 1, (1.0f + m5C) / 15.0f * m28);
    }
    lbl_8087F3C0->mSystem.mLayer = 0;
    lbl_8087F3C0->mSystem.mReplaying = 0;
    m7C = 1;
}

void SkillEffect::fn_8059A1FC(int keep) {
    if (m7C) {
        lbl_8087F3C0->mSystem.mReplaying = 1;
        lbl_8087F3C0->fn_80239DAC(&m2C, 1, !keep);
        lbl_8087F3C0->mSystem.mReplaying = 0;
        m7C = 0;
    }
}

int SkillEffect::fn_8059A264() {
    if (m08 != 0 && m04 != 0 && m13C != 0) {
        return 1;
    }
    return 0;
}

// inferred: dot product (name invented)
static inline float Dot_unk(const atn::Vector3& a, const atn::Vector3& b) {
    return PSVECDotProduct(&a, &b);
}

// inferred: material of the polygon hit (atn::ColliResult_unk::m34); 0x14 is water (name invented)
inline bool IsWater_unk(const atn::ColliResult_unk& res) {
    return res.m34 != 0 && *(unsigned int*)res.m34 == 0x14;
}

// inferred: rotation matrix from euler angles, z then y then x (body of the weak copy 0x800109E0 of
// Event/Puppeteer_CharaTask.cpp), in a matrix of the caller which it returns (the original keeps its address for
// PSMTXMultVec)
static inline atn::Matrix3x4& RotationZYX_unk(atn::Matrix3x4& m, const atn::Vector3& rot) {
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

// inferred: puts a ground effect on the floor under `pos` and turns `rot` to the slope; with `steep`
// the effect is refused on slopes over 30 degrees. Returns 0 when there is no floor (names invented)
extern "C" int fn_8059A298(atn::Vector3* pos, atn::Vector3* rot, int steep) {
    int fail = 0;
    atn::Matrix3x4 m;
    atn::Matrix3x4& r = RotationZYX_unk(m, *rot);
    atn::Vector3 dir;
    dir = atn::Vector3(0.0f, 0.0f, 1.0f);
    PSMTXMultVec(r.m, &dir, &dir);
    atn::Vector3 start = *pos;
    atn::Vector3 from = *pos;
    from += dir * 0.001f;
    from.y += 3.0f;
    atn::Vector3 to = *pos;
    to += dir * 0.001f;
    to.y -= 350.0f;
    atn::Vector3 c;
    atn::Vector3 d;
    unsigned int mask = 0x80080000;
    atn::ColliResult_unk res;
    if (lbl_8087EE98->fn_8004ED34(&res, &from, &to, mask, 0, 0)) {
        if (steep != 0 && Dot_unk(res.m28, atn::Vector3(0.0f, 1.0f, 0.0f)) < 0.8660254f) {
            fail = 1;
        } else {
            if (steep == 0) {
                float limit = cos(0.8726646304130554);
                if (Dot_unk(res.m28, atn::Vector3(0.0f, 1.0f, 0.0f)) < limit) {
                    res.m28 = atn::Vector3(0.0f, 1.0f, 0.0f);
                    res.m10.y += 2.0f;
                }
            }
            bool water = IsWater_unk(res);
            *pos = res.m10;
            *rot = res.m28.ToRotation_unk();
            rot->x += 1.5707964f;
            float flat = cos(0.0872664600610733);
            if (Dot_unk(res.m28, atn::Vector3(0.0f, 1.0f, 0.0f)) >= flat) {
                float best = 1e16f;
                atn::Vector3 offset(0.0f, 0.0f, 15.0f);
                for (int i = 0; i < 4; i++) {
                    atn::Vector3 a = *pos + atn::Vector3(0.0f, 1.0f, 0.0f);
                    atn::Vector3 b = *pos + offset + atn::Vector3(0.0f, 1.0f, 0.0f);
                    if (lbl_8087EE98->fn_8004ED34(&res, &a, &b, mask, 0, 0)) {
                        atn::VecAssign_unk(b, res.m10);
                        b += res.m28 * 2.0f;
                    }
                    c = b;
                    atn::VecAssign_unk(d, b + atn::Vector3(0.0f, -25.0f, 0.0f));
                    if (lbl_8087EE98->fn_8004ED34(&res, &c, &d, mask, 0, 0)) {
                        float limit = cos(0.0872664600610733);
                        if (Dot_unk(res.m28, atn::Vector3(0.0f, 1.0f, 0.0f)) >= limit && res.m10.y < best) {
                            best = res.m10.y;
                            if (best < pos->y) {
                                water = IsWater_unk(res);
                            }
                        }
                    }
                    Mtx ry;
                    PSMTXRotRad(ry, 'y', 1.5707964f);
                    PSMTXMultVec(ry, &offset, &offset);
                }
                if (best < pos->y) {
                    pos->y = best;
                }
            } else {
                pos->y += 2.0f;
            }
            if (water) {
                MapTask* map = lbl_8087F430 != 0 ? lbl_8087F430->GetCurrentMap() : 0;
                if (map != 0 && map->mType == 2 &&
                    ((map->mId == 5 && map->mSubId == 3) || (map->mId == 14 && map->mSubId == 3) ||
                     (map->mId == 24 && map->mSubId == 3) || (map->mId == 35 && map->mSubId == 3))) {
                    pos->y += 2.0f;
                }
            }
        }
    } else {
        fail = 1;
    }
    return !fail;
}
