#ifndef DB_AITABLE_UNK_H
#define DB_AITABLE_UNK_H

// inferred: one row of /boot/ai_table.csv (0x90 bytes, no constructor), the entry of a character
// (CharaTask::m68). Names invented.
struct AiTableEntry_unk {
    int mType;       // inferred: from the id prefix ("np", "em", "fr", "pc", "gn"), -1 if unknown
    int mId;         // inferred: number after the prefix, without '_' (returned by CharaTask::fn_8017AC08)
    // inferred: name of the AI script (fn_8001C1C0)
    char mName[0x20];
    float m28;
    float m2C;
    float m30;
    float m34;       // inferred: m30-m38 picked by the kind of the part in hand (AI/AiCommon_unk fn_8001BD14)
    float m38;
    int m3C;
    int m40;
    int m44;
    int m48;
    float m4C;
    float m50;
    float m54;
    float m58;
    float m5C;
    float m60;
    float m64[9];
    int m88;
    int m8C;
};

// inferred: functions of db/AiTable_unk that other units call
extern "C" void fn_80204958();
extern "C" AiTableEntry_unk* fn_80204E04(int type, int id); // inferred: entry by type (0 = 3) and id

#endif
