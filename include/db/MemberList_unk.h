#ifndef DB_MEMBERLIST_UNK_H
#define DB_MEMBERLIST_UNK_H

extern "C" void* memset(void*, int, unsigned long);

// codegen: one row of /boot/member_list.csv (0x14 bytes): from a level on, which of the 7
// members are in the party (and in the camp, /boot/member_camp_list.csv); the constructor is
// emitted out of line (fn_80217D64) for __construct_new_array
struct MemberList_unk {
    MemberList_unk() { memset(this, 0, sizeof(MemberList_unk)); }

    int mLevel;
    bool mMembers[7];
    unsigned char mMemberCount;
    bool mCampMembers[7];
    unsigned char mCampMemberCount;
};

extern "C" MemberList_unk* fn_80217D9C(int); // inferred: row of a level (src/db/MemberList_unk.cpp)

extern "C" void fn_802179FC();

#endif
