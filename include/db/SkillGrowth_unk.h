#ifndef DB_SKILLGROWTH_UNK_H
#define DB_SKILLGROWTH_UNK_H

#include "atn/ptr_string_base.h"

// codegen: one row of /boot/skill_growth.csv (0x18 bytes) with its two texts of
// /boot/skill_growth_text_xx.u16; constructor and empty destructor emitted out of line for
// __construct_new_array (fn_8021AEF0, fn_8021AF10)
struct SkillGrowth_unk {
    SkillGrowth_unk() {}
    ~SkillGrowth_unk() {}

    int mId;
    int mSkill; // inferred: skill id (fn_80219E6C)
    atn::ptr_string_base<wchar_t, 0> mName;
    atn::ptr_string_base<wchar_t, 0> mText;
};

extern "C" SkillGrowth_unk* fn_8021AF50(int id); // inferred: row of a skill growth id

extern "C" void fn_8021AAB8();
extern "C" int fn_8021AF98(int id);

extern "C" HitInfo_unk* fn_8021AFF4(int id); // inferred: skill data of a skill growth entry
struct HitInfo_unk;

extern "C" HitInfo_unk* fn_8021AFF4(int id);

#endif
