#ifndef DB_STATUSPARAM_UNK_H
#define DB_STATUSPARAM_UNK_H

// inferred: two lists of up to 7 values (":"-separated columns)
struct StatusParamLists_unk {
    StatusParamLists_unk() {
        for (int i = 0; i < 7; i++) {
            mA[i] = 0.0f;
            mB[i] = 0.0f;
        }
    }
    // inferred: copies each list as a block of its own (the upgraded copies at 0x80212840 and
    // 0x80212C34 do not merge the two lists)
    StatusParamLists_unk& operator=(const StatusParamLists_unk& other) {
        *(List_unk*)mA = *(const List_unk*)other.mA;
        *(List_unk*)mB = *(const List_unk*)other.mB;
        return *this;
    }
    struct List_unk {
        float mValues[7];
    };
    float mA[7];
    float mB[7];
};

// inferred: the parameters an equipment adds to a character (0x78 bytes): the first columns of
// /boot/weapon_param.csv and /boot/equip_param.csv, read in the same order (m00-m14, m28, m2C, m20,
// m24, m18, m1C, m30, m34, the lists) and constructed with the same values; CharaStatus::fn_8012D628 and
// fn_8012D714 add them to CharaStatusBase::mParamB. CharaParam_unk (game/CharaStatus.h) has the same
// first members. Names invented.
struct StatusParam_unk {
    StatusParam_unk()
        : m00(0.0f), m04(0.0f), m08(0.0f), m0C(0.0f), m10(1.0f), m14(1.0f), m18(0.0f), m1C(0.0f), m20(0), m24(0),
          m28(0.0f), m2C(0.0f), m30(0), m34(0) {}

    float m00;
    float m04;
    float m08;
    float m0C;
    float m10;
    float m14;
    float m18;
    float m1C;
    int m20;
    int m24;
    float m28;
    float m2C;
    int m30;
    int m34;
    StatusParamLists_unk m38;
    int m70[2];
};

#endif
