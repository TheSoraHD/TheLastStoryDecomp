#ifndef DB_BULLETPARAM_UNK_H
#define DB_BULLETPARAM_UNK_H

#include "db/SkillBase.h"

#include "atn/Csv.h"

// inferred: bullet/skill parameters (0xBC bytes) read from a CSV row by db/ParseUtil_unk.cpp; the rows of
// /boot/skill_param.csv (HitInfo_unk, db/SkillParam_unk.h) and of the item table (ItemParamEntry_unk,
// db/ItemParam_unk.h) extend it. Names invented.
struct BulletParam_unk {
    void fn_80219F84(atn::Csv*, int, char*, wchar_t*, int*, int*);
    void fn_8021A5F8(atn::CsvU*, int, char*, wchar_t*, int*, int*);
    int fn_8021A684();
    bool fn_8021A77C();
    bool fn_8021A7A0();
    bool fn_8021A888();
    bool fn_8021A8D0();
    bool fn_8021A918();
    bool fn_8021A960();
    bool fn_8021A984();
    bool fn_8021A9A8();
    bool fn_8021A9CC();
    bool fn_8021AA48();
    BulletParam_unk(); // 0x8021A4E0

    unsigned char m00;
    signed char mKind; // inferred: 0-6 (tested by fn_8021A684..fn_8021AA48; 2 by CharaStatus::fn_8012DF7C)
    unsigned char m02; // inferred: 4 = the effect is centred on the target (CharaTask::fn_8015F568)
    signed char m03;   // inferred: chance (percent) of applying the status flags m90 (fn_80040B44)
    int mId; // inferred: id (0x1789 tested by CharaTask::vf4C; shown by fn_80149A30 "CIRCLE [%d:%s]")
    const wchar_t* mName; // inferred: texts of the UTF-16 text file (fn_8021A5F8)
    const wchar_t* mText; // inferred: description text (game/TacView)
    // inferred: damage parameters (game/DamageCalc_unk.cpp)
    int m10;
    // inferred: 0x14-0x73 is one aggregate in the original (copied as a block, by words in a loop, by the
    // implicit copy of SkillEffect::fn_805989A4); an anonymous struct keeps the member names
    struct {
        int m14;   // inferred: base physical power
        int m18;   // inferred: random part of the physical power
        int m1C;   // inferred: base magic power (or healing)
        int m20;   // inferred: random part of the magic power
        int m24;   // inferred: levels removed (types 0/1) or gauge added (type 2)
        float m28; // inferred: rate of the attacker's strength
        float m2C; // inferred: rate of the attacker's magic
        float m30; // inferred: rate of the target's defence
        float m34; // inferred: rate of the target's magic defence
        float m38; // inferred: final damage rate
        int m3C;   // inferred: bullet kind passed to fn_8010B250 (EnemyQuarkStand::fn_80348FF4)
        float m40; // inferred: range added to the character reach when mKind is 0 (AI/AiCommon_unk fn_8001BB04;
                   // EnemyTrista::fn_8035DA94 adds CharaParam_unk::m28)
        float m44; // inferred: range used otherwise
        long m48;  // inferred: added to CharaTask::mFB4 by chr::ControlShoot (long: operand order of the add;
                   // a 32-bit field: int, not long, on a 64-bit build)
        float m4C; // inferred: speed of the bullet (gmk::FlamingArrow)
        float m50; // inferred: arc angle of the attack, read in degrees (BattleTask, Em202Spider)
        float m54; // inferred: half height of the attack (BattleTask)
        float m58; // inferred: passed to chr::ControlChant (CharaTask::fn_8015F568)
        int m5C;   // inferred: duration of the hit (CharaTask::fn_801784BC)
        int m60;   // inferred: nonzero: the bullet sticks (game/Bullet); also the time it stays (Bullet::fn_80110858)
        int m64;   // inferred: who the effect reaches: 0 the owner, 1-2 allies, 3-4 enemies (fn_80599C90)
        int m68;
        int m6C; // inferred: id of a second bullet (CharaTask::fn_801784BC); 2 and 5 are tested by fn_80178BFC
        int m70; // inferred: id of a sub bullet (CharaTask::fn_8014C540)
    };
    // inferred: ":"-separated list of the seven element rates (fn_80040588; CharaTask::fn_80179730 tests
    // [0] for the hit flag 0x20, [1] 0x40, [3] 0x400, [4] 0x200)
    float m74[7];
    // inferred: 0x90-0x97 and 0xB4-0xBB are copied as blocks too (anonymous structs, as m14-m70)
    struct {
        db::SkillBase::Condition m90; // inferred: "a:b" pair; Check(0x4000), Check(0x20000) (CharaTask)
        int m94;
    };
    int m98[4]; // inferred: ":"-separated list of percentages applied to mParamB (fn_8012E244)
    int mA8;
    int mAC; // inferred: flags
    int mB0; // inferred: effect id (chr::ControlOverdrive passes it to fn_801070C8)
    struct {
        int mB4;
        float mB8;
    };
};

#endif
