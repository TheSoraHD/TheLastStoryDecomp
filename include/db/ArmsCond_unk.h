#ifndef DB_ARMSCOND_UNK_H
#define DB_ARMSCOND_UNK_H

// inferred: status condition of an equipment (0x14 bytes): two of them in the rows of weapons
// (WeaponParamEntry_unk::mC4), equipment (EquipParamEntry_unk::mE4) and items (ItemParamEntry_unk::mEC),
// copied into the status effects of a character (CharaStatus::mEntries, CharaStatusRef_unk::mEntry).
// mSub is the kind tested by Arms::fn_80044FBC / fn_80045510 and m0C its parameter. Names invented.
struct ArmsCond_unk {
    ArmsCond_unk() : mId(0), mValue(0), mSub(0), m0C(0), m10(0) {}
    int mId;    // inferred: id of the status effect
    int mValue; // 0x04
    int mSub;   // 0x08: inferred: sub id / kind of the condition
    int m0C;    // inferred: parameter of the condition
    int m10;
};

#endif
