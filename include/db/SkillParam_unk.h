#ifndef DB_SKILLPARAM_UNK_H
#define DB_SKILLPARAM_UNK_H

#include "db/BulletParam_unk.h"

// inferred: one row of /boot/skill_param.csv (0xD0 bytes; fn_80219E6C returns it by id): the hit/damage
// description passed to CharaTask::vf3C and vf40 (0x801513D0) and to CharaStatus::fn_8012E244. The
// constructor (0x80219EC4) is not inline. Name invented (from the mangled names of its users).
struct HitInfo_unk : public BulletParam_unk {
    HitInfo_unk();

    int mBC; // inferred: cost of the skill (fn_8003F440)
    int mC0; // inferred: chant time (CharaTask::fn_8015F568)
    int mC4; // inferred: copied to the hit message (CharaTask::fn_80151448); from a field with a two letter
             // prefix, -1 if it is empty
    int mC8; // inferred: id of the bullet the player charges instead (chr::ControlCharge)
    int mCC;

    // inferred: the percentages m98 as an array (CharaTask::fn_80179730 loops over them)
    const int* GetRates_unk() const { return m98; }
};

extern "C" void fn_8021996C();
extern "C" HitInfo_unk* fn_80219EB4();
extern "C" int fn_80219EBC();

namespace atn {
class CsvU;
}

extern "C" void fn_80219F1C(atn::CsvU* csv, int* a, int* b);

#endif
