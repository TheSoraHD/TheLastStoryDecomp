#ifndef DB_REVERBPRESET_UNK_H
#define DB_REVERBPRESET_UNK_H



// inferred: one row of /boot/reverb_preset_param.csv (0x24 bytes, no constructor)
struct ReverbPreset_unk {
    int mId;
    int mType; // inferred: index in sTypes (-1 if not found)
    float m08;
    float m0C;
    float m10;
    float m14;
    float m18;
    float m1C;
    float m20;
};

#endif
