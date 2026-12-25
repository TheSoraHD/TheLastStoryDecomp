#include "atn/RenderSetting_unk.h"
#include "db/BulletParam_unk.h"
#include "MP/Manager2.h"
#include "db/ChapterList_unk.h"
#include "game/CharaStatus.h"
#include "db/WeaponParam_unk.h"
#include "db/ItemParam_unk.h"
#include "db/EquipParam_unk.h"
#include "game/AiTarget.h"
#include "game/GameTask.h"
#include "game/Inventory.h"
#include "atn/Model_unk.h"
#include "chr/ControlBase.h"
#include "game/CharaTask.h"
#include "game/ResHandle.h"
#include "game/HitInfo_unk.h"
#include "db/PlayerParam_unk.h"
#include "macros.h"
#include "math/VecAssign_unk.h"
#include "chr/CharaEquip_unk.h"
#include "game/BattleTask.h"
#include "game/DamageResult_unk.h"
#include "game/GameConfig_unk.h"

struct RandomPick_unk {
    int mThreshold;
    int mValue;
};

// inferred: a file static at the top: in .rodata (0x80737258) it goes before the constants of the first functions
static const RandomPick_unk sRandomPicks_unk[6] = {{30, 0}, {50, 1}, {70, 2}, {80, 3}, {90, 4}, {100, 5}};

// inferred: fixed levels for some kinds of character (0x80737288); names invented
struct FixedLevel_unk {
    int mKind;
    int mLevelA;
    int mLevelB;
};
static const FixedLevel_unk sFixedLevels[15] = {
    {0x31475, 30, 70}, {0x31472, 35, 75}, {0x31476, 40, 80}, {0x315DF, 30, 70}, {0x315E0, 35, 75},
    {0x315E1, 40, 80}, {0x31642, 40, 80}, {0x328FD, 40, 80}, {0x328FE, 35, 75}, {0xAAEC8, 20, 20},
    {0xAAEC5, 38, 38}, {0xAAEC7, 65, 65}, {0xAAEC6, 77, 77}, {0xAAEC4, 99, 99}, {0xAAECB, 90, 90},
};

extern "C" GameConfig_unk* lbl_8087F0A8;

extern "C" GameTask* lbl_8087F430;
extern "C" float fn_800A6BDC(const unsigned char* code); // inferred: evaluates a compiled atn::ParseTree

#include "db/GrowthParseGlobal.h"
// inferred: value of a growth formula for a value of its variable (name invented)
inline float GetCurve_unk(db::GrowthParse& curve, float x) {
    curve.m08 = x;
    return fn_800A6BDC(curve.m04.m00);
}
extern "C" db::GrowthEntry_unk* fn_8020FCE8(int id);
extern "C" MP::Manager2* lbl_8087F610; // inferred: the session manager (MP/Manager2.h)
extern "C" BattleTask* lbl_8087F048; // inferred: the battle manager
extern "C" float fn_80040588(void* obj, CharaStatus* status, int arg);

extern "C" int fn_80219558(int kind);
extern "C" PlayerParam_unk* fn_80219160(int kind, int level); // db/PlayerParam_unk.cpp
extern "C" int fn_8021AF98(int slot);
extern "C" HitInfo_unk* fn_8021AFF4(int slot);

// inferred: name invented
inline int SumRefs_unk(FixedArray_unk<CharaStatusRef_unk, 8>& refs, int id) {
    CharaStatusRef_unk* ref = refs.mData;
    int sum = 0;
    for (unsigned int i = 0; i < refs.mSize; i++, ref++) {
        if (ref->mEntry->mId == id) {
            sum += ref->mEntry->mValue;
        }
    }
    return sum;
}

// inferred: the parts of a character through a reference: the original reloads the count in the loop of
// UpdatePartFlag_unk and keeps an index and an offset (no ctr loop); name invented
inline FixedArray_unk<chr::CharaPart_unk*, 8>& GetParts_unk(CharaTask* chara) {
    return chara->mParts;
}

inline void CharaStatus::UpdatePartFlag_unk() {
    if (mChara != 0) {
        m0C &= ~0x100000;
        m10 &= ~0x100000;
        for (unsigned int i = 0; i < GetParts_unk(mChara).mSize; i++) {
            const chr::CharaPart_unk* const& part = GetParts_unk(mChara).mData[i];
            if (part->m274->mF0 != 0) {
                m0C |= 0x100000;
                m10 |= 0x100000;
                return;
            }
        }
    }
}

// inferred: clears the data (also in game/ItemManager_unk.cpp, InventoryFinish_unk)
inline CharaStatusData_unk::CharaStatusData_unk() {
    memset(this, 0, sizeof(*this));
}

CharaStatusBase::CharaStatusBase() {
    memset(this, 0, sizeof(*this));
}

CharaStatusBase::~CharaStatusBase() {}

extern "C" double pow(double x, double y);

int CharaStatus::fn_8012B028() {
    int level = mParamA.m78 > 69 ? 69 : mParamA.m78;
    return (int)(50.0f * (float)pow((float)level, 2.0)) - m1A8.mExp;
}

// inferred: number of refs with the given id; name invented
inline int CountRefs_unk(FixedArray_unk<CharaStatusRef_unk, 8>& refs, int id) {
    CharaStatusRef_unk* ref = refs.mData;
    int count = 0;
    for (unsigned int i = 0; i < refs.mSize; i++, ref++) {
        if (ref->mEntry->mId == id) {
            count++;
        }
    }
    return count;
}

// inferred: adds `percent` % of the value; the original computes it before the rate of m8C, with a single load of
// the value; name invented
static inline void AddPercent_unk(int& value, int percent) {
    value += (int)((float)(value * percent) / 100.0f);
}

// inferred: name invented
static inline bool IsArenaMode_unk(const MP::Manager2* arena) {
    bool result = true;
    if (arena->mMode != 0 && arena->mMode != 1) {
        result = false;
    }
    return result;
}

// inferred: the session is a multiplayer battle (mode 0 or 1), and the same question without the arena pointer;
// the registers of the original need the two inline levels; names invented
static inline int IsArenaBattle_unk() {
    int result = 0;
    if (lbl_8087F610 != 0 && IsArenaMode_unk(lbl_8087F610)) {
        result = 1;
    }
    return result;
}

static inline int NoEquipParam_unk() {
    return IsArenaBattle_unk();
}

inline bool CharaStatus::IsWeak_unk() {
    bool result = true;
    if ((m0C & 0x80000) != 0x80000 && (m0C & 0x1000000) != 0x1000000) {
        result = false;
    }
    return result;
}

// NONMATCHING: 98.1% - register allocation only: the original keeps zero in r30 and the loop
// pointers of m2CC in r29/r28; ours uses r29 for zero and r28/r30 for the pointers (also as a FixedArray).
inline CharaStatusPairs_unk::CharaStatusPairs_unk() {
    CharaStatusPair_unk* end;
    CharaStatusPair_unk* p;
    p = mData;
    end = mData + 4;
    do {
        memset(p, 0, sizeof(*p));
        p++;
    } while (p < end);
}

CharaStatus::CharaStatus()
    : m240(0), m248(0), mChara(0), m2F4(0.0f), m2F8(0.0f), m2FC(1.0f), m300(0),
      m428(0.0f), m42C(0.0f), m430(0), m434(0.0f), m438(0.0f) {
    memset(m24C, 0, sizeof(m24C));
}

CharaStatus::~CharaStatus() {}

// inferred: level of the character (base, or the part added by m1A8) in a value type of one field (the original
// computes the arguments of fn_8012C6D4 one by one, the last one first; names invented)
struct StatusLevel_unk {
    int mValue;
};
static inline StatusLevel_unk AddedLevel_unk(float level) {
    StatusLevel_unk r;
    r.mValue = (int)level;
    return r;
}
static inline StatusLevel_unk BaseLevel_unk(const CharaStatus* status) {
    StatusLevel_unk r;
    r.mValue = status->mParamA.m78;
    return r;
}

void CharaStatus::fn_8012B3E8() {
    if (mChara == 0 || mChara->m5C == 0) {
        return;
    }
    chr::CharaData_unk* data = mChara->m5C;
    mParamA = data->mParam;
    mParamA.m9C |= mChara->mC10;
    ChapterEntry_unk* info = lbl_8087F430 != 0 ? lbl_8087F430->m10D4 : 0;
    int bonus = 0;
    int extra = 0;
    if (lbl_8087F0A8->mPlayer.m284 != 0 && mChara->mType == 2 && info != 0 && fn_8020FCE8(mChara->m5C->mC8)) {
        if (mChara->mFlag22 == 1 || (mChara->m5C->mParam.m9C & 0x20000) == 0x20000) {
            bonus = (int)((float)info->m58 * lbl_8087F0A8->mDifficulty[lbl_8087F0A8->mCurrentLevel].mLevelMulBoss + 0.2f);
            bonus += lbl_8087F0A8->mDifficulty[lbl_8087F0A8->mCurrentLevel].mLevelAddBoss;
            extra = MAX(0, (bonus - 70) * 20 + 1000);
        } else {
            bonus = (int)((float)info->m58 * lbl_8087F0A8->mDifficulty[lbl_8087F0A8->mCurrentLevel].mLevelMul + 0.2f);
            bonus += lbl_8087F0A8->mDifficulty[lbl_8087F0A8->mCurrentLevel].mLevelAdd;
            bonus = MIN(bonus, MAX(info->m58, 60));
        }
    }
    if (lbl_8087F430 != 0 && mChara->mType == 2) {
        bonus += lbl_8087F430->fn_80375B78(1);
    }
    int no = mChara->m5C->mC8;
    int level = (bonus + BaseLevel_unk(this).mValue) + AddedLevel_unk(m1A8.m08).mValue;
    int add = m1C - ((m0C & 0x400) ? 3 : 0);
    fn_8012C6D4(&mParamA, level, add, no);
    mParamA.m84 += (int)m1A8.m0C;
    mParamA.m00 += m1A8.m10 + extra;
    mParamA.m04 += m1A8.m14 + extra;
    mParamA.m08 += m1A8.m18;
    mParamA.m0C += m1A8.m1C;
    mParamA.m94 += m1A8.m20;
    if (lbl_8087F0A8->mPlayer.m284 != 0 && mChara->mType == 2 && info != 0 && !fn_8020FCE8(mChara->m5C->mC8)) {
        mParamA.m84 = (int)((float)mParamA.m84 * lbl_8087F0A8->mDifficulty[lbl_8087F0A8->mCurrentLevel].mHPMul + 0.2f);
        mParamA.m84 += lbl_8087F0A8->mDifficulty[lbl_8087F0A8->mCurrentLevel].mHPAdd;
        mParamA.m00 *= lbl_8087F0A8->mDifficulty[lbl_8087F0A8->mCurrentLevel].mAttack;
        mParamA.m00 += lbl_8087F0A8->mDifficulty[lbl_8087F0A8->mCurrentLevel].mAttackAdd;
        mParamA.m04 *= lbl_8087F0A8->mDifficulty[lbl_8087F0A8->mCurrentLevel].mAttack;
        mParamA.m04 += lbl_8087F0A8->mDifficulty[lbl_8087F0A8->mCurrentLevel].mAttackAdd;
    }
    fn_8012D180();
}

void CharaStatus::fn_8012B988() {
    if (mChara == 0 || mChara->m5C == 0) {
        return;
    }
    mParamB = mParamA;
    mParamB.m78 = MAX(1, mParamB.m78 + m1C - ((m0C & 0x400) == 0x400 ? 3 : 0));
    if (mChara->mType == 2 && (lbl_8087F0A8->mTitle.mEasyModeType == 2 || !fn_8020FCE8(mChara->m5C->mC8)) &&
        lbl_8087F430 != 0) {
        int n = lbl_8087F430->fn_80370174(282);
        if (n > 0) {
            float rate = MAX(0.1f, 1.0f - 0.2f * n);
            mParamB.m84 *= rate;
            mParamB.m00 *= rate;
            mParamB.m04 *= rate;        }
    }
    if (mChara != 0 && mChara->mType == 2 && mChara->m5C->mC8 >= 0) {
        mParamB.m7C += m424;
    }
    int kind = fn_80219558(mChara->m50);
    chr::CharaPart_unk* partA = mChara->m648;
    if (kind == 3) {
        chr::CharaPart_unk* partB = mChara->m64C;
        if (partA != 0 && partB != 0) {
            fn_8012D714(&mParamB, partA->m274, partB->m274);
        }
    } else if (partA != 0) {
        fn_8012D628(&mParamB, partA->m274);
    }
    if (!NoEquipParam_unk()) {
        for (int i = 0; i < 5; i++) {
            if (mChara->m680[i] != 0) {
                fn_8012D628(&mParamB, mChara->m680[i]->m414);
            }
        }
    }
    float a = 0.0f;
    float b = a;
    float c = a;
    float e = a;
    float d = a;
    a += 0.005f * CountRefs_unk(mRefs, 2);
    b += mParamB.m08 * SumRefs_unk(mRefs, 0x1C) / 100.0f;
    b += mParamB.m08 * SumRefs_unk(mRefs, 0x1D) / 100.0f;
    b += mParamB.m08 * SumRefs_unk(mRefs, 0x24) / 100.0f;
    d += mParamB.m0C * SumRefs_unk(mRefs, 0x1E) / 100.0f;
    d += mParamB.m0C * SumRefs_unk(mRefs, 0x1F) / 100.0f;
    d += mParamB.m0C * SumRefs_unk(mRefs, 0x24) / 100.0f;
    c += mParamB.m00 * SumRefs_unk(mRefs, 0x20) / 100.0f;
    c += mParamB.m00 * SumRefs_unk(mRefs, 0x21) / 100.0f;
    e += mParamB.m04 * SumRefs_unk(mRefs, 0x20) / 100.0f;
    e += mParamB.m04 * SumRefs_unk(mRefs, 0x21) / 100.0f;
    float ratio = mParamB.m84 > 0 ? m04 / mParamB.m84 : 0.0f;
    float t = 1.0f - ratio;
    t *= t;
    c += mParamB.m00 * t * CountRefs_unk(mRefs, 0x27);
    int bonus = SumRefs_unk(mRefs, 0x3A);
    AddPercent_unk(mParamB.m84, bonus);
    mParamB.m8C += a;
    mParamB.m08 = MAX(mParamB.m08 + b, 1.0f);
    mParamB.m00 = MAX(mParamB.m00 + c, 1.0f);
    mParamB.m0C = MAX(mParamB.m0C + d, 1.0f);
    mParamB.m04 = MAX(mParamB.m04 + e, 1.0f);
    if (mChara->mType != 2) {
        mParamB.m84 = MIN(mParamB.m84, 99999);
        mParamB.m08 = MIN(mParamB.m08, 9999.0f);
        mParamB.m00 = MIN(mParamB.m00, 9999.0f);
        mParamB.m0C = MIN(mParamB.m0C, 9999.0f);
        mParamB.m04 = MIN(mParamB.m04, 9999.0f);
        mParamB.m94 = MIN(mParamB.m94, 9999);
    }
    if (fn_80134134(0x46) != 0) {
        mParamB.m98 = MIN(MAX(mParamB.m98 + SumRefs_unk(mRefs, 0x46), 1), 5);
        m224 = MIN(m224, mParamB.m98);
    }
    if (IsWeak_unk()) {
        mParamB.m08 -= mParamB.m08 * m428;
        mParamB.m0C -= mParamB.m0C * m428;
    }
    m04 = MIN(m04, (float)mParamB.m84);
    m14 = 0;
    UpdatePartFlag_unk();
}

void CharaStatus::fn_8012C6D4(CharaParam_unk* param, int level, int arg, int id) {
    param->m78 = MAX(1, level);
    int total = MAX(1, level + arg);
    if (mChara == 0 || mChara->mType != 2) {
        param->m78 = MIN(99, MAX(1, level));
        total = MIN(99, MAX(1, level + arg));
    }
    if (lbl_8087F610 == 0 && mChara != 0 && mChara->mType == 2) {
        if (lbl_8087F430 != 0 && lbl_8087F430->fn_80370174(283) == 0) {
            param->m78 = MIN(69, MAX(1, level));
            total = MIN(69, MAX(1, level + arg));
        } else {
            param->m78 = MIN(999, MAX(1, level));
            total = MIN(999, MAX(1, level + arg));
        }
    }
    db::GrowthEntry_unk* curves = fn_8020FCE8(id);
    if (curves == 0) {
        return;
    }
    if (lbl_8087F610 != 0) {
        int cap = 60;
        if (mChara != 0 && mChara->mType == 2) {
            cap = 120;
        }
        if (lbl_8087F430 != 0 && lbl_8087F430->fn_80370174(283) > 0) {
            cap = 120;
        }
        int over = MAX(0, total - cap);
        int lv = MIN(total, cap);
        param->m84 = over * 50 + MAX(1, (int)GetCurve_unk(curves->m40, lv));
        param->m00 = over * 3 + MAX(1.0f, GetCurve_unk(curves->m04, lv));
        param->m08 = over * 3 + MAX(1.0f, GetCurve_unk(curves->m1C, lv));
        param->m04 = over * 3 + MAX(1.0f, GetCurve_unk(curves->m10, lv));
        param->m0C = over * 3 + MAX(1.0f, GetCurve_unk(curves->m28, lv));
        param->m94 = over * 3 + MAX(1, (int)GetCurve_unk(curves->m34, lv));
    } else {
        param->m84 = MAX(1, (int)GetCurve_unk(curves->m40, total));
        param->m00 = MAX(1.0f, GetCurve_unk(curves->m04, total));
        param->m08 = MAX(1.0f, GetCurve_unk(curves->m1C, total));
        param->m04 = MAX(1.0f, GetCurve_unk(curves->m10, total));
        param->m0C = MAX(1.0f, GetCurve_unk(curves->m28, total));
        param->m94 = MAX(1, (int)GetCurve_unk(curves->m34, total));
    }
}

inline bool TestBit_unk(const unsigned int* bits, int bit) {
    unsigned int mask = 1 << (bit % 32);
    return (bits[bit / 32] & mask) == mask;
}
inline void SetBit_unk(unsigned int* bits, int bit) {
    unsigned int old = bits[bit / 32];
    bits[bit / 32] = old | (1u << (bit % 32));
}

// inferred: counterpart of fn_80134674 (never emitted on its own); name invented
inline void CharaStatus::ClearBit_unk(int bit) {
    if ((unsigned int)bit > 127) {
        return;
    }
    if (TestBit_unk(m1A8.mBits, bit)) {
        unsigned int old = m1A8.mBits[bit / 32];
        m1A8.mBits[bit / 32] = old & ~(1u << (bit % 32));
    }
}

// inferred: sets (as fn_80134674) or clears one of the 128 bits, if it changes; the helpers take the words (names
// invented)
static inline void PutBit_unk(unsigned int* bits, int bit) {
    if ((unsigned int)bit > 127) {
        return;
    }
    if (!TestBit_unk(bits, bit)) {
        unsigned int old = bits[bit / 32];
        bits[bit / 32] = old | (1u << (bit % 32));
    }
}
static inline void TakeBit_unk(unsigned int* bits, int bit) {
    if ((unsigned int)bit > 127) {
        return;
    }
    if (TestBit_unk(bits, bit)) {
        unsigned int old = bits[bit / 32];
        bits[bit / 32] = old & ~(1u << (bit % 32));
    }
}

void CharaStatus::fn_8012CE4C(int kind) {
    PlayerParam_unk* set = fn_80219160(kind, mParamA.m78);
    if (set == 0) {
        return;
    }
    for (int i = 0; i < 128; i++) {
        bool allowed = true;
        if (lbl_8087F430 != 0) {
            switch (i) {
            case 10:
            case 13:
                if (kind == 2) {
                    if (lbl_8087F430->fn_80370174(283) == 0) {
                        allowed = false;
                    }
                } else if (lbl_8087F430->fn_80370174(5) > 0) {
                    allowed = false;
                }
                break;
            case 9:
                if (lbl_8087F430->fn_80370174(136) > 0) {
                    allowed = false;
                }
                break;
            case 61:
                if (kind == 2) {
                    if (lbl_8087F430->fn_80370174(283) == 0) {
                        allowed = false;
                    }
                } else if (lbl_8087F430->fn_80370174(286) > 0) {
                    allowed = false;
                }
                break;
            case 62:
            case 63:
                if (kind == 2 && lbl_8087F430->fn_80370174(283) == 0) {
                    allowed = false;
                }
                break;
            case 2:
                if (lbl_8087F430->fn_80370174(287) > 0) {
                    allowed = false;
                }
                break;
            case 14:
            case 16:
                if ((kind == 2 || kind == 3) && lbl_8087F430->fn_80370174(283) == 0 &&
                    lbl_8087F0A8->m194 == 0) {
                    allowed = false;
                }
                break;
            }
        }
        if (allowed && set->mSkills[i] != 0 && !fn_801346C8(i)) {
            PutBit_unk(m1A8.mBits, i);
        }
        if (!allowed || set->mSkills[i] == 0) {
            if (fn_801346C8(i)) {
                TakeBit_unk(m1A8.mBits, i);
            }
        }
    }
}

void CharaStatus::fn_8012D180() {
    int kind = fn_80219558(mChara->m50);
    if (kind < 0 || 7 <= kind) {
        return;
    }
    PlayerParam_unk* set = fn_80219160(kind, mParamA.m78);
    if (set == 0) {
        return;
    }
    if (lbl_8087F610 != 0) {
        return;
    }
    fn_8012CE4C(kind);
    int ids[6];
    HitInfo_unk* items[6];
    int owned[6];
    for (int i = 0; i < 6; i++) {
        ids[i] = fn_8021AF98(set->mSlots[i]);
        items[i] = fn_8021AFF4(set->mSlots[i]);
        bool ok = false;
        if (lbl_8087EE68 != 0 && items[i] != 0) {
            ok = true;
        }
        owned[i] = ok ? (int)lbl_8087EE68->fn_800185B4(mChara, items[i]) : 0;
    }
    for (int i = 0; i < 4; i++) {
        m2CC.mData[(unsigned int)i] = CharaStatusPair_unk(0);
    }
    switch (kind) {
    case 0:
        m2CC[0] = CharaStatusPair_unk(ids[1]);
        m2CC[3] = CharaStatusPair_unk(ids[5]);
        break;
    case 1:
        if (owned[3] == 0) {
            m2CC[0] = CharaStatusPair_unk(ids[1]);
        } else {
            m2CC[0] = CharaStatusPair_unk(ids[3]);
        }
        if (lbl_8087F430 != 0 && lbl_8087F430->fn_80370174(909) == 1) {
            m2CC[3] = CharaStatusPair_unk(1730);
        } else {
            m2CC[3] = CharaStatusPair_unk(ids[5]);
        }
        break;
    case 2:
    case 3:
        if (owned[4] != 0) {
            m2CC[0] = CharaStatusPair_unk(ids[4]);
        }
        m2CC[3] = CharaStatusPair_unk(ids[5]);
        break;
    case 4:
        if (owned[4] == 0) {
            m2CC[0] = CharaStatusPair_unk(ids[1]);
        } else {
            m2CC[0] = CharaStatusPair_unk(ids[4]);
        }
        if (lbl_8087F430 != 0 && lbl_8087F430->fn_80370174(908) == 1) {
            m2CC[3] = CharaStatusPair_unk(6042);
        } else {
            m2CC[3] = CharaStatusPair_unk(ids[5]);
        }
        break;
    case 6:
        if (owned[4] == 0) {
            m2CC[0] = CharaStatusPair_unk(ids[1]);
        } else {
            m2CC[0] = CharaStatusPair_unk(ids[4]);
        }
        m2CC[3] = CharaStatusPair_unk(ids[5]);
        break;
    case 5:
        if (owned[1] == 0) {
            m2CC[0] = CharaStatusPair_unk(ids[3]);
        } else {
            m2CC[0] = CharaStatusPair_unk(ids[1]);
        }
        m2CC[3] = CharaStatusPair_unk(ids[5]);
        break;
    }
}

void CharaStatus::fn_8012D628(CharaParam_unk* dst, const StatusParam_unk* src) {
    if (src == 0) {
        return;
    }
    dst->m00 += src->m00;
    dst->m04 += src->m04;
    dst->m08 += src->m08;
    dst->m0C += src->m0C;
    dst->m10 *= src->m10;
    dst->m14 *= src->m14;
    dst->m28 += src->m28;
    dst->m2C += src->m2C;
    dst->m20 += src->m20;
    dst->m24 += src->m24;
    dst->m18 += src->m18;
    dst->m1C += src->m1C;
    dst->m30 += src->m30;
    dst->m34 += src->m34;
}

void CharaStatus::fn_8012D714(CharaParam_unk* dst, const StatusParam_unk* a, const StatusParam_unk* b) {
    if (a == 0 || b == 0) {
        return;
    }
    dst->m00 += (a->m00 + b->m00) / 2.0f;
    dst->m04 += (a->m04 + b->m04) / 2.0f;
    dst->m08 += (a->m08 + b->m08) / 2.0f;
    dst->m0C += (a->m0C + b->m0C) / 2.0f;
    dst->m10 *= (a->m10 + b->m10) / 2.0f;
    dst->m14 *= (a->m14 + b->m14) / 2.0f;
    dst->m28 += (a->m28 + b->m28) / 2.0f;
    dst->m2C += (a->m2C + b->m2C) / 2.0f;
    dst->m20 += (a->m20 + b->m20) / 2;
    dst->m24 += (a->m24 + b->m24) / 2;
    dst->m18 += (a->m18 + b->m18) / 2.0f;
    dst->m1C += (a->m1C + b->m1C) / 2.0f;
    dst->m30 += (a->m30 + b->m30) / 2;
    dst->m34 += (a->m34 + b->m34) / 2;
}

void CharaStatus::fn_8012D8B8() {
    m04 = (float)mParamB.m84;
    if (mChara != 0 && mChara->mType == 0) {
        m08 = 0.0f;
    } else {
        m08 = (float)mParamB.m88;
    }
    fn_8013322C(0xFFFFFFFF);
    if (mChara != 0) {
        mChara->vf48();
    }
    m300 = SumRefs_unk(mRefs, 57);
    m428 = 0.0f;
    m244 = m04;
    m14 = 0;
}

// inferred: first ref with the given id (read only: the original loads the count again for the sum that follows);
// name invented
static inline const CharaStatusRef_unk* FirstRef_unk(const FixedArray_unk<CharaStatusRef_unk, 8>& refs, int id) {
    const CharaStatusRef_unk* ref = refs.mData;
    for (unsigned int i = 0; i < refs.mSize; i++, ref++) {
        if (ref->mEntry->mId == id) {
            return ref;
        }
    }
    return 0;
}

// inferred: sum of the refs of another character, any sub id; name invented
static inline int SumRefsOf_unk(CharaStatus* status, int id) {
    return status->fn_80134168(id, -1);
}

// The method is const: m0C is loaded before the int-to-float constant.
float CharaStatus::fn_8012DB04() const {
    int n = m430;
    if ((m0C & 0x8) == 0x8) {
        n += 3;
    } else if ((m0C & 0x200) == 0x200) {
        n += 2;
    }
    if ((m0C & 0x800000) == 0x800000) {
        n += 4;
    }
    float rate = 1.0f - 0.1f * n;
    if ((m18 & 0x8) == 0 && (m18 & 0x800000) == 0) {
        if ((m0C & 0x800) == 0x800 && m434 < 180.0f) {
            rate = MIN(MAX(rate - 0.6f * (180.0f - m434) / 180.0f, 0.05f), 1.0f);
        }
        if ((m0C & 0x800) == 0x800 && mChara != 0 && mChara->mC58.mC4 != 0) {
            CharaStatus* status = &mChara->mC58.mC4->mStatus;
            if (FirstRef_unk(status->mRefs, 68) != 0) {
                int sum = SumRefsOf_unk(status, 68);
                rate = MIN(MAX(rate - 0.1f * sum / 100.0f, 0.05f), 1.0f);
            }
        }
    }
    if ((m0C & 0x1000000) == 0x1000000) {
        rate = 0.05f;
    }
    return rate;
}

void CharaStatus::fn_8012DD70() {
    if ((m0C & 0x20) == 0x20) {
        return;
    }
    m04 = 0.0f;
    if ((m0C & 0x100) == 0x100) {
        mChara->fn_80167038();
    }
    if ((m0C & 0x10000) == 0x10000) {
        mChara->fn_80167640();
    }
    if ((m0C & 0x40) == 0x40) {
        mChara->fn_80166544();
    }
    fn_8013322C(0xFFFFFFFF);
    fn_8013310C(0x20, 0);
    if (m300 <= 0 && m224 > 0) {
        m224--;
    }
    m428 = 0.0f;
    m430 = 0;
    m434 = 0.0f;
    m438 = 0.0f;
}

void CharaStatus::fn_8012DF7C(int damage, unsigned int flags, HitInfo_unk* hit) {
    int kind2 = 0;
    int bit8 = 0;
    int bit9 = 0;
    int noBit21 = 0;
    int power = 0;
    if (hit != 0) {
        kind2 = hit->mKind == 2;
        bit8 = (hit->mAC >> 8) & 1;
        bit9 = (hit->mAC >> 9) & 1;
        noBit21 = (hit->mAC & 0x200000) != 0x200000;
        power = hit->m94;
    }
    if ((m0C & 0x1000) != 0x1000 || (hit != 0 && hit->fn_8021A8D0() != 0)) {
        if (kind2 == 0 && (flags & 0x20) == 0x20 && bit8 != 0) {
            m04 = 0.0f;
        } else {
            m04 -= damage;
        }
        fn_801333E4();
        if (m04 <= 0.0f) {
            fn_8012DD70();
            return;
        }
    }
    int result = fn_8012F440(flags, power, kind2, damage, bit8, bit9, noBit21);
    if (result != 0 && mChara != 0 && lbl_8087F430 != 0 && lbl_8087F430->fn_80375184() && lbl_8087F048 != 0) {
        if (result > 0) {
            if (mChara->mType == 2) {
                lbl_8087F048->fn_801092C8(8, mChara, 0, 0);
            } else {
                lbl_8087F048->fn_801092C8(9, mChara, 0, 0);
            }
        } else if (result < 0) {
            if (mChara->mType == 2) {
                lbl_8087F048->fn_801092C8(10, mChara, 0, 0);
            } else {
                lbl_8087F048->fn_801092C8(11, mChara, 0, 0);
            }
        }
    }
}

// inferred: percentages of a hit applied to mParamB; name invented
inline void CharaStatus::ApplyRates_unk(HitInfo_unk* hit) {
    float rateB;
    float rateA = (float)hit->m98[0] / 100.0f;
    rateB = rateA;
    if ((hit->mAC & 0x20) == 0x20) {
        rateA = 0.0f;
    }
    if ((hit->mAC & 0x2) == 0x2) {
        rateB = 0.0f;
    }
    mParamB.m00 += mParamB.m00 * rateA;
    mParamB.m04 += mParamB.m04 * rateB;
    float rateC = (float)hit->m98[1] / 100.0f;
    mParamB.m08 += mParamB.m08 * rateC;
    mParamB.m0C += mParamB.m0C * rateC;
    m14 |= hit->mAC;
}

void CharaStatus::fn_8012E244(HitInfo_unk* hit) {
    if (mChara != 0 && mChara->mFlag2) {
        ApplyRates_unk(hit);
        return;
    }
    if ((float)hit->m98[2] < 0.0f) {
        if ((mChara->m5C->mParam.m9C & 0x40000) == 0x40000) {
            mParamB.m8C -= 0.0001f;
        } else if (fn_80040588(&hit->m74, this, 0) <= 0.0f) {
            mParamB.m8C += (float)hit->m98[2] / 100.0f;
        }
    } else {
        mParamB.m8C += (float)hit->m98[2] / 100.0f;
    }
    mParamB.m90 += (float)hit->m98[3] / 100.0f;
    ApplyRates_unk(hit);
    int flag = 0;
    if (hit->fn_8021A8D0()) {
        flag = 1;
    }
    fn_8012F440(hit->m90.mFlags, hit->m94, flag, 0, (hit->mAC >> 8) & 1, (hit->mAC >> 9) & 1, ((hit->mAC & 0x200000) != 0x200000));
}

int CharaStatus::fn_8012E534() {
    return (m0C >> 12) & 1;
}

extern "C" HitInfo_unk* fn_80219344(CharaTask* chara, int slot);

extern "C" atn::RenderConfig* lbl_8087EFA8;
inline float atn::RenderConfig::GetFrameSpeed_unk() const {
    return m3A4;
}
extern "C" atn::Task* lbl_8087F9E8;

// inferred: helpers of fn_8012E540 (names invented): direction the character faces, the opposite one, and the
// damage display of the regeneration loss (the stack slots of the vectors ask for the inline levels)
static inline atn::Vector3 Front_unk(CharaTask* chara) {
    atn::Vector3 dir(0.0f, 0.0f, 1.0f);
    Mtx rot;
    PSMTXRotRad(rot, 'y', chara->mRot.y);
    PSMTXMultVec(rot, &dir, &dir);
    return dir;
}
static inline void ShowDamage_unk(BattleTask* battle, CharaTask* chara, DamageResult_unk& damage) {
    battle->fn_80108C10(&damage, chara->vfAC(), 0, chara, 0, 0);
}
static inline atn::Vector3 Back_unk(CharaTask* chara) {
    atn::Vector3 dir = Front_unk(chara);
    return atn::Vector3(-dir.x, -dir.y, -dir.z);
}
// inferred: status update run every frame (regeneration, status timers, refs timers)
void CharaStatus::fn_8012E540() {
    if (!IsState_unk(0x1000) && (m0C & 0x20) != 0x20 && mChara != 0 && !mChara->mFlag2) {
        m04 += mParamB.m84 * mParamB.m8C / 30.0f;
        if (m04 < 1.0f) {
            CharaTask* effect;
            FixedArray_unk<CharaHit_unk, 8>& hits = mChara->m12D0;
            CharaHit_unk* it;
            for (effect = 0, it = mChara->m12D0.begin(); it != hits.end(); it++) {
                if (it->mHit->fn_8021A960() && it->mHit->m98[2] < 0.0f && (it->mHit->mAC & 0x20) == 0x20) {
                    effect = it->m10;
                    break;
                }
            }
            if (effect != 0 && lbl_8087F048 != 0) {
                bool saved = false;
                if (lbl_8087F610 != 0) {
                    saved = lbl_8087F610->m99BC;
                    if (!saved) {
                        lbl_8087F610->m99BC = 1;
                    }
                }
                lbl_8087F048->fn_800FDE60(effect, mChara, Back_unk(mChara));
                if (lbl_8087F610 != 0) {
                    lbl_8087F610->m99BC = saved;
                }
            } else {
                m04 = 1.0f;
            }
        } else {
            m04 = MIN(m04, (float)mParamB.m84);
        }
    }
    if (!IsState_unk(0x20) && !IsState_unk(0x4000000)) {
        if (mChara != 0 && mChara->mType == 0) {
            if (mChara->mC58.mC0 != 0) {
                bool ok = true;
                if (mChara->m55C == 6 && mChara->m560 >= 13 && mChara->m560 <= 14) {
                    ok = false;
                }
                if (ok) {
                    float rate = lbl_8087F048 != 0 ? lbl_8087F048->fn_8010CCD0(mChara) : 1.0f;
                    if (fn_80134134(5) != 0) {
                        rate *= 1.0f + SumRefs_unk(mRefs, 5) / 100.0f;
                    }
                    m08 += rate * (mParamB.m88 * mParamB.m90 / 30.0f);
                }
            }
        } else {
            m08 += mParamB.m88 * mParamB.m90 / 30.0f;
        }
        if (m08 > (float)mParamB.m88) {
            m08 = (float)mParamB.m88;
        }
        if (m08 < 0.0f) {
            m08 = 0.0f;
        }
    }
    int bit;
    for (int i = 0; i < 32; i++) {
        bit = 1 << i;
        if ((m0C & bit) == bit && m24C[i] > 0) {
            m24C[i]--;
            if (mChara != 0 && mChara->mType == 0) {
                if (lbl_8087F0A8->mInput.fn_8012476C(0x22) && bit == (bit & 0x80)) {
                    m24C[i] -= 4;
                }
                m24C[i] = MAX(m24C[i], 0);
            }
            if (m24C[i] == 0) {
                unsigned int mask = 1 << (unsigned int)i; // inferred: shifted again in the original (0x8012EA1C)
                fn_8013322C(mask);
                if (bit == (bit & 1)) {
                    atn::Vector3 dir(0.0f, 0.0f, -0.001f);
                    Mtx rot;
                    PSMTXRotRad(rot, 'y', mChara->mRot.y);
                    PSMTXMultVec(rot, &dir, &dir);
                    mChara->vf44();
                    mChara->fn_8015E7A0(dir, -1, 0);
                } else if (bit == (bit & (int)0x80000000)) {
                    mChara->vf88();
                } else if (bit == (bit & 0x80)) {
                    mChara->fn_80166A54();
                } else if (bit == (bit & 0x400000)) {
                    mChara->fn_80168190();
                } else if (bit == (bit & 0x2)) {
                    mChara->fn_80168EA0();
                } else if (bit == (bit & 0x8000)) {
                    mChara->fn_801687D8();
                } else if (bit == (bit & 0x4)) {
                    mChara->fn_80168E60();
                } else if (bit == (bit & 0x10000)) {
                    mChara->fn_80167640();
                } else if (bit == (bit & 0x80000)) {
                    mChara->fn_80168F3C();
                    m428 = 0.0f;
                } else if (bit == (bit & 0x400)) {
                    mChara->fn_80168F94();
                } else if (bit == (bit & 0x2000000)) {
                    if (lbl_8087F048 != 0) {
                        lbl_8087F048->fn_80107FC8(&mChara->mMotion);
                    }
                }
            }
            if (bit == (bit & 0x400000) && m24C[i] % 90 == 0) {
                DamageResult_unk damage;
                damage.mType = 1;
                damage.mDamage = MAX(mParamB.m84 / 20, 1);
                if (m04 <= damage.mDamage) {
                    damage.mDamage = (int)(m04 - 1.0f);
                }
                if (damage.mDamage > 0) {
                    BattleTask* effect = lbl_8087F048;
                    if (effect != 0) {
                        ShowDamage_unk(effect, mChara, damage);
                    }
                    if (mChara == 0 || !mChara->mFlag2) {
                        fn_8012DF7C(damage.mDamage, 0, 0);
                    }
                }
            }
        }
    }
    if (lbl_8087F9E8 != 0 && (lbl_8087F9E8->mFlags & 1) != 1 && (lbl_8087F9E8->mFlags & 4) != 4 && HasTimer_unk() &&
        !(mChara->m55C == 6 && mChara->m560 == 132)) {
        m2F4 -= lbl_8087EFA8->GetFrameSpeed_unk();
    }
    CharaStatusRef_unk* it = mRefs.begin();
    while (it != mRefs.end()) {
        if (it->m0C == 0) {
            mRefs.erase(it);
        } else if (it->m0C > 0) {
            it->m0C--;
            it++;
        } else {
            it++;
        }
    }
    if ((m0C & 0x800) == 0x800) {
        m434 += lbl_8087EFA8->GetFrameSpeed_unk();
    } else if (m430 > 0) {
        m438 -= lbl_8087EFA8->GetFrameSpeed_unk();
        if (m438 < 0.0f) {
            m430 = 0;
        }
    }
    m244 += MIN(0.005f * m04, m04 - m244);
}

void CharaStatus::fn_8012F034(float amount) {
    if (mChara->fn_8016E484()) {
        if (!fn_80219344(mChara, 5)) {
            return;
        }
    } else if (m2CC[3].m[0] <= 0) {
        return;
    }
    static const float sFactors[5] = {0.6f, 0.8f, 1.0f, 1.2f, 1.4f};
    amount *= m2FC;
    float old = m228;
    amount *= 1.0f + (float)SumRefs_unk(mRefs, 53) / 100.0f;
    if (mChara != 0 && mChara->m50 == 1) {
        amount *= sFactors[m1A8.m54.m00 > 4 ? 4 : m1A8.m54.m00];
    }
    m228 += amount;
    if (old < 1.0f && m228 >= 1.0f) {
        mChara->fn_8017AC2C();
    }
}

// inferred: the character of a status (name invented; read through an inline, found with the Val_unk probe)
static inline CharaTask* CharaOf_unk(const CharaStatus* status) {
    return status->mChara;
}

void CharaStatus::fn_8012F188(float amount) {
    if (lbl_8087F430 != 0 && !lbl_8087F430->fn_80375184()) {
        return;
    }
    if (CharaOf_unk(this) == 0 || !CharaOf_unk(this)->mFlag28) {
        return;
    }
    if ((m1A8.mBits[1] & 0x20000000) != 0x20000000) {
        return;
    }
    float max = 10.0f;
    if ((m1A8.mBits[1] & 0x80000000) != 0x80000000) {
        max = 5.0f;
        if ((m1A8.mBits[1] & 0x40000000) != 0x40000000) {
            max = 3.0f;
        }
    }
    int before = fn_8012F3D8();
    float rate = 1.0f;
    if (CharaOf_unk(this)->fn_801789D8(0, 0x2000)) {
        rate *= 1.5f;
    }
    m42C = MIN(MAX(m42C + amount * rate, 0.0f), max - 0.1f);
    int after = fn_8012F3D8();
    if (before < after && after > 1 && lbl_8087F048 != 0) {
        lbl_8087F048->fn_8010652C(CharaOf_unk(this));
        lbl_8087F048->fn_801061BC(mChara, &mChara->mMotion, after - 1);
    }
}

int CharaStatus::fn_8012F3D8() {
    if (mChara == 0 || !mChara->mFlag28) {
        return 0;
    }
    if (m42C < 0.0f) {
        return 0;
    }
    if (m42C < 3.0f) {
        return 1;
    }
    if (m42C < 5.0f) {
        return 2;
    }
    return 3;
}


// inferred: applies (remove == 0) or removes the status flags `flags`; returns 1 when a status
// started, -1 when it was resisted, 0 otherwise. Names of the arguments are invented.
int CharaStatus::fn_8012F440(int flags, int power, int remove, int damage, int strong, int both, int effect) {
    unsigned int old = m0C;
    if (damage > 0) {
        fn_8013322C(0x10);
    }
    if (remove != 0) {
        if (both != 0 || (m10 & flags) == 0) {
            fn_8013322C(flags);
        } else {
            for (int i = 0; i < 32; i++) {
                unsigned int bit = 1 << i;
                if ((bit & flags) == bit && (m10 & bit) != bit) {
                    fn_8013322C(bit);
                }
            }
        }
    } else {
        fn_8013310C(flags, both);
    }
    int result = 0;
    unsigned int immune = m18 | m240;
    if ((old & 0x20) == 0x20 && (m0C & 0x20) != 0x20) {
        mChara->fn_800D246C(0);
        mChara->m58C = 0;
        if (mChara->mType == 0) {
            mChara->fn_8015EFAC(0x2D);
        } else {
            mChara->fn_8015EFAC(0xF);
        }
        if (m300 > 0) {
            m300--;
        }
    }
    if ((old & 0x20) != 0x20 && (m0C & 0x20) == 0x20) {
        m0C &= ~0x20;
        fn_8012DD70();
    }
    if ((old & 0x1) == 0x1 && (m0C & 0x1) != 0x1) {
        mChara->fn_80168048();
    } else if ((old & 0x1) != 0x1 && (m0C & 0x1) == 0x1) {
        if ((immune & 0x1) == 0 && mChara->GetFlag22_unk() != 1) {
            if (strong) {
                fn_80133130(0x1, 1, both);
            } else {
                fn_80133130(0x1, power > 0 ? power : 900, both);
            }
            mChara->fn_80167F1C();
            if (effect) {
                BattleTask* fx = lbl_8087F048;
                fx->fn_80108F38(&mChara->fn_801781B0(), 0x1);
            }
            result = 1;
        } else {
            fn_8013322C(0x1);
            result = -1;
        }
    }
    if ((old & 0x400000) == 0x400000 && (m0C & 0x400000) != 0x400000) {
        mChara->fn_80168190();
    } else if ((old & 0x400000) != 0x400000 && (m0C & 0x400000) == 0x400000) {
        if ((immune & 0x400001) == 0) {
            fn_80133130(0x400000, power > 0 ? power : 900, both);
            mChara->fn_80168170();
            if (effect) {
                BattleTask* fx = lbl_8087F048;
                fx->fn_80108F38(&mChara->fn_801781B0(), 0x400000);
            }
            result = 1;
        } else {
            fn_8013322C(0x400000);
            result = -1;
        }
    }
    if ((old & 0x8000) == 0x8000 && (m0C & 0x8000) != 0x8000) {
        mChara->fn_801687D8();
    } else if ((old & 0x8000) != 0x8000 && (m0C & 0x8000) == 0x8000) {
        if ((immune & 0x8000) == 0) {
            fn_80133130(0x8000, power > 0 ? power : 300, both);
            mChara->fn_80168788();
            if (effect) {
                BattleTask* fx = lbl_8087F048;
                fx->fn_80108F38(&mChara->fn_801781B0(), 0x8000);
            }
            result = 1;
        } else {
            fn_8013322C(0x8000);
            result = -1;
        }
    }
    if ((old & 0x100) == 0x100 && (m0C & 0x100) != 0x100) {
        mChara->fn_80167038();
    } else if ((old & 0x100) != 0x100 && (m0C & 0x100) == 0x100) {
        if ((immune & 0x100) == 0 && (m0C & 0x40) != 0x40 && (m0C & 0x10000) != 0x10000 && (m0C & 0x10) != 0x10 &&
            mChara->mType != 0) {
            CharaTask* chara = mChara;
            if (chara->mType == 2) {
                chara->fn_80166D3C(0);
                result = 1;
            } else if (chara->mType == 0 || chara->mType == 3) {
                chara->fn_80166D3C(1);
                result = 1;
            }
            if (effect) {
                BattleTask* fx = lbl_8087F048;
                fx->fn_80108F38(&mChara->fn_801781B0(), 0x100);
            }
        } else {
            fn_8013322C(0x100);
            result = -1;
        }
    }
    if ((old & 0x40) == 0x40 && (m0C & 0x40) != 0x40) {
        mChara->fn_80166544();
    } else if ((old & 0x40) != 0x40 && (m0C & 0x40) == 0x40) {
        if ((immune & 0x40) == 0) {
            if (strong) {
                mChara->fn_8016624C(1);
            } else {
                mChara->fn_80166760();
            }
            if (effect) {
                BattleTask* fx = lbl_8087F048;
                fx->fn_80108F38(&mChara->fn_801781B0(), 0x40);
            }
            result = 1;
        } else {
            fn_8013322C(0x40);
            result = -1;
        }
    }
    if ((old & 0x80) == 0x80 && (m0C & 0x80) != 0x80) {
        mChara->fn_80166A54();
    } else if (remove == 0 && ((unsigned int)flags & 0x80) == 0x80) {
        if ((immune & 0x80) == 0 && (m0C & 0x40) != 0x40 && (m0C & 0x100) != 0x100 && (m0C & 0x4000) != 0x4000 &&
            (m0C & 0x10000) != 0x10000 && (m0C & 0x10) != 0x10) {
            fn_80133130(0x80, power > 0 ? power : 150, both);
            if ((old & 0x80) != 0x80) {
                mChara->fn_8016676C();
            }
            if ((old & 0x80) != 0x80 && effect) {
                BattleTask* fx = lbl_8087F048;
                fx->fn_80108F38(&mChara->fn_801781B0(), 0x80);
            }
            result = 1;
        } else {
            fn_8013322C(0x80);
            result = -1;
        }
    }
    if ((old & 0x10000) == 0x10000 && (m0C & 0x10000) != 0x10000) {
        mChara->fn_80167640();
    } else if ((old & 0x10000) != 0x10000 && (m0C & 0x10000) == 0x10000) {
        if ((immune & 0x10000) == 0 && (m0C & 0x40) != 0x40 && (m0C & 0x100) != 0x100 && (m0C & 0x4000) != 0x4000 &&
            (m0C & 0x80) != 0x80 && (m0C & 0x10) != 0x10) {
            if (mChara->mType == 2) {
                mChara->fn_80167344(0);
                result = 1;
            } else if (mChara->mType == 0 || mChara->mType == 3) {
                mChara->fn_80167344(1);
                result = 1;
            }
            if (effect) {
                BattleTask* fx = lbl_8087F048;
                fx->fn_80108F38(&mChara->fn_801781B0(), 0x10000);
            }
        } else {
            fn_8013322C(0x10000);
            result = -1;
        }
    }
    if ((old & 0x10) == 0x10 && (m0C & 0x10) != 0x10) {
        if (mChara->m55C == 6 && mChara->m560 == 0x6A) {
            mChara->fn_80167C34();
        }
    } else if ((old & 0x10) != 0x10 && (m0C & 0x10) == 0x10) {
        if ((immune & 0x10) == 0) {
            mChara->fn_8016794C();
            if (effect) {
                BattleTask* fx = lbl_8087F048;
                fx->fn_80108F38(&mChara->fn_801781B0(), 0x10);
            }
            result = 1;
        } else {
            fn_8013322C(0x10);
            result = -1;
        }
    }
    if ((old & 0x4000) == 0x4000 && (m0C & 0x4000) != 0x4000) {
        mChara->fn_801684A0();
    } else if ((old & 0x4000) != 0x4000 && (m0C & 0x4000) == 0x4000) {
        if ((immune & 0x4000) == 0 && (m0C & 0x40) != 0x40 && (m0C & 0x100) != 0x100 && (m0C & 0x10000) != 0x10000 &&
            (m0C & 0x80) != 0x80 && (m0C & 0x10) != 0x10) {
            if (effect) {
                BattleTask* fx = lbl_8087F048;
                fx->fn_80108F38(&mChara->fn_801781B0(), 0x4000);
            }
            result = 1;
        } else {
            fn_8013322C(0x4000);
            result = -1;
        }
    }
    if ((old & 0x20000) == 0x20000 && (m0C & 0x20000) != 0x20000) {
    } else if ((old & 0x20000) != 0x20000 && (m0C & 0x20000) == 0x20000) {
        if ((immune & 0x20000) == 0) {
            result = 1;
        } else {
            fn_8013322C(0x20000);
            result = -1;
        }
    }
    if ((old & 0x4) == 0x4 && (m0C & 0x4) != 0x4) {
        mChara->fn_80168E60();
    } else if ((old & 0x4) != 0x4 && (m0C & 0x4) == 0x4) {
        if ((immune & 0x4) == 0) {
            fn_80133130(0x4, power > 0 ? power : 600, both);
            mChara->fn_80168E04();
            if (effect) {
                BattleTask* fx = lbl_8087F048;
                fx->fn_80108F38(&mChara->fn_801781B0(), 0x4);
            }
            result = 1;
        } else {
            fn_8013322C(0x4);
            result = -1;
        }
    }
    if ((old & 0x2) == 0x2 && (m0C & 0x2) != 0x2) {
        mChara->fn_80168E60();
    } else if ((old & 0x2) != 0x2 && (m0C & 0x2) == 0x2) {
        if ((immune & 0x2) == 0) {
            fn_80133130(0x2, power > 0 ? power : 450, both);
            mChara->fn_80168E80();
            if (effect) {
                BattleTask* fx = lbl_8087F048;
                fx->fn_80108F38(&mChara->fn_801781B0(), 0x2);
            }
            result = 1;
        } else {
            fn_8013322C(0x2);
            result = -1;
        }
    }
    if ((old & 0x8) == 0x8 && (m0C & 0x8) != 0x8) {
    } else if ((old & 0x8) != 0x8 && (m0C & 0x8) == 0x8) {
        if ((immune & 0x8) == 0) {
            fn_80133130(0x8, power > 0 ? power : 600, both);
            if (effect && !((old & 0x400) != 0x400 && (m0C & 0x400) == 0x400)) {
                BattleTask* fx = lbl_8087F048;
                fx->fn_80108F38(&mChara->fn_801781B0(), 0x8);
            }
            result = 1;
        } else {
            fn_8013322C(0x8);
            result = -1;
        }
    }
    if ((old & 0x200) == 0x200 && (m0C & 0x200) != 0x200) {
    } else if ((old & 0x200) != 0x200 && (m0C & 0x200) == 0x200) {
        if ((immune & 0x208) == 0) {
            fn_80133130(0x200, power > 0 ? power : 600, both);
            if (effect) {
                BattleTask* fx = lbl_8087F048;
                fx->fn_80108F38(&mChara->fn_801781B0(), 0x200);
            }
            result = 1;
        } else {
            fn_8013322C(0x200);
            result = -1;
        }
    }
    if ((old & 0x80000) == 0x80000 && (m0C & 0x80000) != 0x80000) {
        mChara->fn_80168F3C();
    } else if ((old & 0x80000) != 0x80000 && (m0C & 0x80000) == 0x80000) {
        if ((immune & 0x80000) == 0) {
            lbl_8087F048->fn_801067D0(mChara, &mChara->mMotion);
            fn_80133130(0x80000, power > 0 ? power : 600, both);
            mChara->fn_80168EC0();
            if (both) {
                m428 = 0.2f;
            } else {
                m428 = 0.1f;
            }
        } else {
            fn_8013322C(0x80000);
            m428 = 0.0f;
        }
    }
    if ((old & 0x40000) == 0x40000 && (m0C & 0x40000) != 0x40000) {
    } else if ((old & 0x40000) != 0x40000 && (m0C & 0x40000) == 0x40000) {
        if ((immune & 0x40000) == 0) {
            lbl_8087F048->fn_801067D0(mChara, &mChara->mMotion);
            if (effect) {
                BattleTask* fx = lbl_8087F048;
                fx->fn_80108F38(&mChara->fn_801781B0(), 0x40000);
            }
            fn_80133130(0x40000, -1, both);
            result = 1;
        } else {
            fn_8013322C(0x40000);
            result = -1;
        }
    }
    if ((old & 0x400) == 0x400 && (m0C & 0x400) != 0x400) {
        mChara->fn_80168F94();
    } else if ((old & 0x400) != 0x400 && (m0C & 0x400) == 0x400) {
        if ((immune & 0x400) == 0) {
            fn_80133130(0x400, power > 0 ? power : 600, both);
            mChara->fn_80168F5C();
            if (effect && !((old & 0x1000000) != 0x1000000 && (m0C & 0x1000000) == 0x1000000)) {
                BattleTask* fx = lbl_8087F048;
                fx->fn_80108F38(&mChara->fn_801781B0(), 0x400);
            }
            result = 1;
        } else {
            fn_8013322C(0x400);
            result = -1;
        }
    }
    if ((old & 0x1000000) == 0x1000000 && (m0C & 0x1000000) != 0x1000000) {
    } else if ((old & 0x1000000) != 0x1000000 && (m0C & 0x1000000) == 0x1000000) {
        if ((immune & 0x1000000) == 0) {
            fn_80133130(0x1000000, power > 0 ? power : 240, both);
            if (effect) {
                BattleTask* fx = lbl_8087F048;
                fx->fn_80108F38(&mChara->fn_801781B0(), 0x1000000);
            }
            result = 1;
        } else {
            fn_8013322C(0x1000000);
            result = -1;
        }
    }
    if ((old & 0x800000) == 0x800000 && (m0C & 0x800000) != 0x800000) {
    } else if ((old & 0x800000) != 0x800000 && (m0C & 0x800000) == 0x800000) {
        if ((immune & 0x800008) == 0) {
            fn_80133130(0x800000, power > 0 ? power : 600, both);
            if (effect && !((old & 0x1000000) != 0x1000000 && (m0C & 0x1000000) == 0x1000000)) {
                BattleTask* fx = lbl_8087F048;
                fx->fn_80108F38(&mChara->fn_801781B0(), 0x800000);
            }
            result = 1;
        } else {
            fn_8013322C(0x800000);
            result = -1;
        }
    }
    if ((old & 0x2000000) == 0x2000000 && (m0C & 0x2000000) != 0x2000000) {
        if (lbl_8087F048 != 0) {
            lbl_8087F048->fn_80107FC8(&mChara->mMotion);
        }
    } else if ((old & 0x2000000) != 0x2000000 && (m0C & 0x2000000) == 0x2000000) {
        if ((immune & 0x2000000) == 0) {
            BattleTask* fx = lbl_8087F048;
            if (fx != 0) {
                CharaTask* chara = mChara;
                atn::Model* motion = chara->GetModel_unk();
                fx->fn_80107F20(motion, motion, chara->vf90());
            }
            fn_80133130(0x2000000, power > 0 ? power : 240, both);
            if (effect) {
                BattleTask* fx = lbl_8087F048;
                fx->fn_80108F38(&mChara->fn_801781B0(), 0x2000000);
            }
            result = 1;
        } else {
            fn_8013322C(0x2000000);
            result = -1;
        }
    }
    if (mChara != 0 && lbl_8087F048 != 0 && effect) {
        MtxPtr node = mChara->GetModel_unk()->GetNodeMtx_unk("spine1");
        if (node == 0) {
            node = mChara->GetModel_unk()->GetNodeMtx_unk("hips");
        }
        atn::Vector3 pos;
        if (node != 0) {
            atn::VecAssign_unk(pos, ((atn::Matrix3x4*)node)->GetTrans_unk());
        } else {
            pos = mChara->mPos;
        }
        lbl_8087F048->fn_80101524(&pos, &mChara->mRot, old, m0C, mChara);
    }
    return result;
}

void CharaStatus::fn_8013310C(unsigned int flags, int both) {
    m0C |= flags;
    if (both) {
        m10 |= flags;
    }
}

void CharaStatus::fn_80133130(unsigned int flags, int value, int both) {
    fn_8013310C(flags, both);
    for (int i = 0; i < 32; i++) {
        if ((flags & (1 << i)) == (1 << i)) {
            m24C[i] = value;
        }
    }
}

// inferred: clears the status flags `flags` and their values; auto-inlined into the functions above (with
// -ipa file), as the original does: an inline copy keeps the registers of the bit loop swapped
void CharaStatus::fn_8013322C(unsigned int flags) {
    m0C &= ~flags;
    m10 &= ~flags;
    for (int i = 0; i < 32; i++) {
        if ((flags & (1 << i)) == (1 << i)) {
            m24C[i] = 0;
        }
    }
    UpdatePartFlag_unk();
}

int CharaStatus::fn_801333A4(unsigned int mask) {
    for (int i = 0; i < 32; i++) {
        if ((mask & (1 << i)) == (1 << i)) {
            return m24C[i];
        }
    }
    return -1;
}

void CharaStatus::fn_801333E4() {
    m04 = MIN(MAX(m04, 0.0f), (float)mParamB.m84);
    m08 = MIN(MAX(m08, 0.0f), (float)mParamB.m88);
}

int CharaStatus::fn_801334CC(int level) {
    if (level >= 99) {
        return 0;
    }
    level = level > 69 ? 69 : level;
    int need = (int)(50.0f * (float)pow((float)level, 2.0));
    return need;
}

inline const FixedLevel_unk* FindFixedLevel_unk(int kind) {
    for (int i = 0; i < 15; i++) {
        if (kind == sFixedLevels[i].mKind) {
            return &sFixedLevels[i];
        }
    }
    return 0;
}

inline CharaStatusClearPair_unk::CharaStatusClearPair_unk() { memset(this, 0, sizeof(*this)); }

// inferred: scratch status used to compute the stats of a level (0x13C bytes on the stack of
// fn_8013354C); name invented
struct StatusSim_unk {
    StatusSim_unk()
        : mC0(0), mC4(0), mC8(6), mCC(0), mD0(0), m120(0), m121(0), m122(0), m123(0), m124(100.0f), m128(100),
          m12C(0), m130(0), m134(1.0f), m138(1.0f) {
        memset(mD4, 0, sizeof(mD4));
        memset(mD8, 0, sizeof(mD8));
        memset(m108, 0, sizeof(m108));
        for (int i = 0; i < 4; i++) {
            memset(&mE8[i], 0, sizeof(mE8[i]));
        }
    }
    CharaParam_unk mParam;
    int mC0;
    int mC4;
    int mC8;
    int mCC;
    int mD0;
    unsigned char mD4[4];
    unsigned char mD8[16];
    CharaStatusClearPair_unk mE8[4];
    unsigned char m108[20];
    unsigned char m11C[4];
    unsigned char m120;
    unsigned char m121;
    unsigned char m122;
    unsigned char m123;
    float m124;
    int m128;
    int m12C;
    int m130;
    float m134;
    float m138;
};

int CharaStatus::fn_8013354C(int exp, LevelUpResult_unk* result) {
    int level = mParamA.m78;
    if (level >= 99) {
        return 0;
    }
    exp += (int)((float)(exp * SumRefs_unk(mRefs, 44)) / 100.0f);
    int count = 0;
    int need = fn_801334CC(level);
    m1A8.m00 += exp;
    m1A8.mExp += exp;
    while (m1A8.mExp >= need) {
        if (mParamA.m78 >= 99) {
            break;
        }
        mParamA.m78++;
        m1A8.m08 += 1.0f;
        m1A8.mExp -= need;
        need = fn_801334CC(mParamA.m78);
        count++;
    }
    if (count > 0) {
        fn_8012B3E8();
    }
    if (count > 0) {
        StatusSim_unk before;
        fn_8012C6D4(&before.mParam, level, 0, mChara->m5C->mC8);
        StatusSim_unk after;
        fn_8012C6D4(&after.mParam, mParamA.m78, 0, mChara->m5C->mC8);
        result->m08 = after.mParam.m78 - before.mParam.m78;
        result->m0C = after.mParam.m84 - before.mParam.m84;
        result->m10 = after.mParam.m00 - before.mParam.m00;
        result->m18 = after.mParam.m08 - before.mParam.m08;
        result->m14 = after.mParam.m04 - before.mParam.m04;
        result->m1C = after.mParam.m0C - before.mParam.m0C;
        result->m20 = after.mParam.m94 - before.mParam.m94;
    }
    return count;
}

void CharaStatus::fn_80133B30(int level) {
    bool up = m1C < level;
    m1C = level;
    fn_8012B3E8();
    fn_8012B988();
    if (!up) {
        m04 = MIN(m04, (float)mParamB.m84);
    }
}

int CharaStatus::fn_80133BD8(int force) const {
    int level = mParamB.m78;
    if (lbl_8087F430 != 0 && lbl_8087F430->m10D4 != 0) {
        level = lbl_8087F430->m10D4->m54;
        level += mParamB.m7C;
        level += lbl_8087F430->fn_80375B78(1);
    }
    if (fn_8020FCE8(mChara->m5C->mC8)) {
        if (mChara->mFlag22 == 1 || (mChara->m5C->mParam.m9C & 0x20000) == 0x20000) {
            level += lbl_8087F0A8->mDifficulty[lbl_8087F0A8->mCurrentLevel].mLevelAddBoss;
        } else {
            level += lbl_8087F0A8->mDifficulty[lbl_8087F0A8->mCurrentLevel].mLevelAdd;
        }
    }
    level += (int)m1A8.m08;
    if (lbl_8087F610 == 0 || force != 0) {
        const FixedLevel_unk* fixed = FindFixedLevel_unk(mChara->m50);
        if (fixed != 0) {
            if (lbl_8087F430 != 0 && lbl_8087F430->fn_80370174(283) == 0) {
                level = fixed->mLevelA;
            } else {
                level = fixed->mLevelB;
            }
        }
    }
    if (lbl_8087F610 == 0 && mChara != 0 && mChara->mType == 2) {
        if (lbl_8087F430 != 0 && lbl_8087F430->fn_80370174(283) == 0) {
            level = MIN(69, MAX(1, level));
        } else {
            level = MIN(999, MAX(1, level));
        }
    }
    return MAX(1, level);
}

void CharaStatus::fn_80133E24(int id, int sub) {
    ArmsCond_unk* it = mEntries.begin();
    while (it != mEntries.end()) {
        if ((sub < 0 || it->mSub == sub) && (id < 0 || it->mId == id)) {
            mEntries.erase(it);
        } else {
            it++;
        }
    }
}

ArmsCond_unk* CharaStatus::fn_80133EE8(int id) {
    ArmsCond_unk* entry = mEntries.mData;
    for (unsigned int i = 0; i < mEntries.mSize; i++, entry++) {
        if (entry->mId == id) {
            return entry;
        }
    }
    return 0;
}

int CharaStatus::fn_80133F18(int id, int sub) {
    int sum = 0;
    ArmsCond_unk* entry = mEntries.mData;
    for (unsigned int i = 0; i < mEntries.mSize; i++, entry++) {
        if ((id < 0 || entry->mId == id) && (sub < 0 || entry->mSub == sub)) {
            sum += entry->mValue;
        }
    }
    return sum;
}

int CharaStatus::fn_80133F6C(int id, int sub) {
    int count = 0;
    ArmsCond_unk* entry = mEntries.mData;
    for (unsigned int i = 0; i < mEntries.mSize; i++, entry++) {
        if ((id < 0 || entry->mId == id) && (sub < 0 || entry->mSub == sub)) {
            count++;
        }
    }
    return count;
}

// inferred: name invented
inline CharaStatusRef_unk* CharaStatus::FindRef_unk(int id, unsigned int key) {
    CharaStatusRef_unk* it = mRefs.mData;
    for (unsigned int i = 0; i < mRefs.mSize; i++, it++) {
        if (it->mEntry->mId == id && it->m04 == key) {
            return it;
        }
    }
    return 0;
}

void CharaStatus::fn_80133FBC(const CharaStatusRef_unk& ref, int replace) {
    if (replace) {
        CharaStatusRef_unk* found = FindRef_unk(ref.mEntry->mId, ref.m04);
        if (found != 0) {
            found->m0C = ref.m0C;
            return;
        }
    }
    mRefs.TryPushBack_unk(ref);
}

void CharaStatus::fn_8013407C() {
    if (mChara == 0) {
        return;
    }
    CharaStatusRef_unk* it = mRefs.begin();
    while (it != mRefs.end()) {
        if (it->m08 == mChara) {
            mRefs.erase(it);
        } else {
            it++;
        }
    }
}

CharaStatusRef_unk* CharaStatus::fn_80134134(int id) {
    CharaStatusRef_unk* ref = mRefs.mData;
    for (unsigned int i = 0; i < mRefs.mSize; i++, ref++) {
        if (ref->mEntry->mId == id) {
            return ref;
        }
    }
    return 0;
}

int CharaStatus::fn_80134168(int id, int sub) {
    int sum = 0;
    CharaStatusRef_unk* ref = mRefs.mData;
    for (unsigned int i = 0; i < mRefs.mSize; i++, ref++) {
        ArmsCond_unk* entry = ref->mEntry;
        if (entry->mId == id && (sub < 0 || entry->mSub == sub)) {
            sum += entry->mValue;
        }
    }
    return sum;
}

int CharaStatus::fn_801341B8(int id, int sub) {
    int sum = 0;
    CharaStatusRef_unk* ref = mRefs.mData;
    for (unsigned int i = 0; i < mRefs.mSize; i++, ref++) {
        ArmsCond_unk* entry = ref->mEntry;
        if (entry->mId == id && (sub < 0 || entry->mSub == sub)) {
            sum += entry->m10;
        }
    }
    return sum;
}

bool CharaStatus::fn_80134208() {
    int type = mChara->m5C->m120[2];
    bool result = true;
    if (type != 1 && type != 0) {
        result = false;
    }
    return result;
}

bool CharaStatus::fn_80134234() {
    return mChara->m5C->m11C == 2;
}

bool CharaStatus::fn_80134250() {
    return mChara->m5C->m120[2] == 4;
}

bool CharaStatus::fn_80134270() {
    return mChara->m5C->m120[2] == 2;
}

bool CharaStatus::fn_80134290() {
    return mChara->m5C->m120[2] == 3;
}

bool CharaStatus::fn_801342B0() {
    return mChara->m5C->m120[2] == 3;
}


extern "C" int rand();

extern "C" void* fn_8021AF50(int stat);

void CharaStatus::fn_801342D0(const ItemParamEntry_unk* item, int stat) {
    float value = 0.0f;
    float amount = item->mB8;
    int type = item->mB4;
    if (1 <= type && type <= 7) {
        value = amount;
        type = stat;
    } else if (8 <= type && type <= 10) {
        if (fn_8021AF50(stat)) {
            value = amount;
        }
    } else if (type == 11) {
        value = amount;
    }
    int msg = -1;
    switch (type) {
    case 1:
        m1A8.m10 += value;
        mParamA.m00 += value;
        mParamB.m00 += value;
        msg = 0x18;
        break;
    case 2:
        m1A8.m18 += value;
        mParamA.m08 += value;
        mParamB.m08 += value;
        msg = 0x19;
        break;
    case 3:
        m1A8.m14 += value;
        mParamA.m04 += value;
        mParamB.m04 += value;
        msg = 0x1A;
        break;
    case 4:
        m1A8.m1C += value;
        mParamA.m0C += value;
        mParamB.m0C += value;
        msg = 0x1B;
        break;
    case 5:
        m1A8.m20 += (int)value;
        mParamA.m94 += (int)value;
        mParamB.m94 += (int)value;
        msg = 0x1C;
        break;
    case 6:
        m1A8.m0C += value;
        mParamA.m84 += (int)value;
        mParamB.m84 += (int)value;
        msg = 0x17;
        break;
    case 8:
        m1A8.m54.m00 += (int)value;
        msg = 0x1D;
        break;
    case 9:
        m1A8.m54.m04 += (int)value;
        msg = 0x1E;
        break;
    case 11:
        if (lbl_8087F430 != 0) {
            int n = (int)value;
            n += lbl_8087F430->fn_80370174(218);
            lbl_8087F430->fn_80370320(218, MIN(n, 990), 0);
            msg = 0x1F;
        }
        break;
    }
    if (lbl_8087F048 != 0 && msg >= 0 && mChara != 0) {
        lbl_8087F048->fn_801092C8(msg, mChara, (int)value, 0);
    }
    fn_8012B3E8();
}

void CharaStatus::fn_8013459C() {
    if (lbl_8087F0A8->mPlayer.mEnemyRandOfs != 0) {
        bool active = false;
        if (lbl_8087F430 != 0 && lbl_8087F430->m5694 != 0) {
            active = true;
        }
        if (active) {
            int r = rand() % 100;
            for (int i = 0; i < 6; i++) {
                if (r < sRandomPicks_unk[i].mThreshold) {
                    m424 = sRandomPicks_unk[i].mValue;
                    break;
                }
            }
        } else {
            m424 = 0;
        }
    }
}

void CharaStatus::fn_80134674(int bit) {
    if ((unsigned int)bit > 127) {
        return;
    }
    if (!TestBit_unk(m1A8.mBits, bit)) {
        SetBit_unk(m1A8.mBits, bit);
    }
}

bool CharaStatus::fn_801346C8(int bit, int arg) {
    if (bit < 0 || 128 <= bit) {
        return false;
    }
    unsigned int mask = 1 << (bit % 32);
    return (m1A8.mBits[bit / 32] & mask) == mask;
}

void CharaStatus::fn_80134724(int add) {
    int value = m430 + add;
    m430 = MIN(MAX(value, 0), 4);
    m434 = 0.0f;
    if (m430 > 0) {
        m438 = 150.0f;
    }
}

void CharaStatus::fn_80134774(int index, int on) {
    if (index < 0) {
        return;
    }
    if (index >= 4) {
        return;
    }
    if (on) {
        m230 |= (unsigned char)(1 << index);
    } else {
        m230 &= (unsigned char)~(1 << index);
    }
}

bool CharaStatus::fn_801347C8(int index) {
    if (0 <= index && index < 4) {
        return (m230 & (1 << index)) == (1 << index);
    }
    return false;
}

extern "C" chr::CharaData_unk* fn_8020A888(int id);

// inferred: item in slot (kind, index), replaced by the candidate items A or B (equipment preview)
inline int PickItem_unk(int item, int kind, int index, int kindA, int indexA, int itemA, int kindB, int indexB,
                        int itemB) {
    if (kindA == kind && indexA == index) {
        item = itemA;
    }
    if (kindB == kind && indexB == index) {
        item = itemB;
    }
    return item;
}

// inferred: parameters of character `id` with the candidate equipment applied (used by menus)
CharaParam_unk fn_80134800(CharaStatus* status, int id, int kindA, int indexA, int itemA, int kindB, int indexB,
                           int itemB) {
    CharaParam_unk param;
    chr::CharaData_unk* data = fn_8020A888(id);
    if (data == 0) {
        return param;
    }
    param = data->mParam;
    status->fn_8012C6D4(&param, param.m78 + (int)status->m1A8.m08,
                        status->m1C - ((status->m0C & 0x400) ? 3 : 0), data->mC8);
    param.m84 += (int)status->m1A8.m0C;
    param.m00 += status->m1A8.m10;
    param.m04 += status->m1A8.m14;
    param.m08 += status->m1A8.m18;
    param.m0C += status->m1A8.m1C;
    param.m94 += status->m1A8.m20;
    param.m78 = MAX(1, param.m78 + status->m1C - ((status->m0C & 0x400) == 0x400 ? 3 : 0));
    Inventory::Equip_unk* equip = &Inventory::instance_->mEquip[id];
    if (id == 3) {
        WeaponParamEntry_unk* a = fn_80206B14(
            0, PickItem_unk(equip->mWeapons[0].mId, 1, 0, kindA, indexA, itemA, kindB, indexB, itemB));
        WeaponParamEntry_unk* b = fn_80206B14(
            0, PickItem_unk(equip->mWeapons[1].mId, 1, 1, kindA, indexA, itemA, kindB, indexB, itemB));
        status->fn_8012D714(&param, a, b);
    } else {
        WeaponParamEntry_unk* a = fn_80206B14(
            0, PickItem_unk(equip->mWeapons[0].mId, 1, 0, kindA, indexA, itemA, kindB, indexB, itemB));
        status->fn_8012D628(&param, a);
    }
    if (!NoEquipParam_unk()) {
        for (int i = 0; i < 4; i++) {
            EquipParamEntry_unk* acc = fn_8020ED84(
                i, PickItem_unk(equip->mProtectors[i].mId, 2, i, kindA, indexA, itemA, kindB, indexB, itemB));
            status->fn_8012D628(&param, acc);
        }
    }
    float bonus = 0.0f;
    float b = bonus;
    float c = bonus;
    float d = bonus;
    float e = bonus;
    for (int i = 0; i < 2; i++) {
        if (i == 1 && id != 3) {
            break;
        }
        WeaponParamEntry_unk* weapon = fn_80206B14(
            0, PickItem_unk(equip->mWeapons[i].mId, 1, i, kindA, indexA, itemA, kindB, indexB, itemB));
        if (weapon != 0) {
            for (int j = 0; j < 2; j++) {
                ArmsCond_unk* entry = &weapon->mC4[j];
                if (entry->mId == 0x20 && entry->mSub == 1) {
                    c += 0.01f * entry->mValue;
                    e += 0.01f * entry->mValue;
                }
            }
        }
    }
    for (int i = 0; i < 4; i++) {
        EquipParamEntry_unk* acc = fn_8020ED84(
            i, PickItem_unk(equip->mProtectors[i].mId, 2, i, kindA, indexA, itemA, kindB, indexB, itemB));
        if (acc != 0) {
            for (int j = 0; j < 2; j++) {
                ArmsCond_unk* entry = &acc->mE4[j];
                if (entry->mId == 0x24 && entry->mSub == 1) {
                    b += 0.01f * entry->mValue;
                    d += 0.01f * entry->mValue;
                }
                if (entry->mId == 0x3A && entry->mSub == 1) {
                    bonus += 0.01f * entry->mValue;
                }
            }
        }
    }
    b *= param.m08;
    d *= param.m0C;
    c *= param.m00;
    e *= param.m04;
    param.m84 += (int)(param.m84 * bonus);
    param.m84 = MIN(MAX(param.m84, 1), 99999);
    param.m08 = MIN(MAX(param.m08 + b, 1.0f), 9999.0f);
    param.m00 = MIN(MAX(param.m00 + c, 1.0f), 9999.0f);
    param.m0C = MIN(MAX(param.m0C + d, 1.0f), 9999.0f);
    param.m04 = MIN(MAX(param.m04 + e, 1.0f), 9999.0f);
    param.m94 = MIN(MAX((float)param.m94, 1.0f), 9999.0f);
    param.m84 = MIN(param.m84, 99999);
    param.m08 = MIN(param.m08, 9999.0f);
    param.m00 = MIN(param.m00, 9999.0f);
    param.m0C = MIN(param.m0C, 9999.0f);
    param.m04 = MIN(param.m04, 9999.0f);
    param.m94 = MIN(param.m94, 9999);
    return param;
}
