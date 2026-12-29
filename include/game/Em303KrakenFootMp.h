#ifndef GAME_EM303KRAKENFOOTMP_H
#define GAME_EM303KRAKENFOOTMP_H

#include "atn/EfpHandle_unk.h"
#include "atn/LH_Binary.h"
#include "game/ResHandle.h"
#include "game/SpecialEnemyBase.h"

namespace gs {
struct WarpPoint;
}

// inferred from __vt__17Em303KrakenFootMp (0x80787290): leg of the kraken (multiplayer). Data file
// "/database/chara/special/" + db_name (default "db_em303_00_00.csv"). The factory allocates 0x1528 bytes
// (SpecialEnemyBase.cpp).
class Em302KrakenMp;
class Em303KrakenFootMp : public SpecialEnemyBase {
public:
    Em303KrakenFootMp(atn::Task* parent, EnemyInfo_unk* info);
    virtual ~Em303KrakenFootMp();
    virtual int vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf24();
    virtual void vf3C(HitMsg_unk* hit, int);
    virtual void vf40(HitMsg_unk* hit);
    virtual void vf54();
    virtual void vf80(const atn::Vector3& pos, const atn::Vector3& offset);
    virtual void vfEC();
    virtual void vfFC();
    virtual void vf100(int state);
    virtual void vf104();
    virtual void vf108();
    virtual void vf110(SpecialState_unk* state);
    virtual void vf114(const SpecialState_unk* state);

    void fn_802E5B30(Em302KrakenMp* kraken); // inferred: sets the kraken (m14F0)
    void fn_802E5CD0(const char* text, int length); // inferred: reads the data file
    void fn_802E7740(); // inferred: action state machine (m14E4)
    void fn_802E8084(int kind);
    inline void Reset_unk(); // inferred: starts the damage reaction
    inline void SetState_unk(int state);   // inferred: names invented
    inline void PlayMotion_unk(int motion);
    inline void FaceTarget_unk();
    void UpdateColli_unk(); // inferred: inline (name invented)

    atn::LH_Binary m14D4;    // inferred: data file
    int m14DC;
    int m14E0;
    int m14E4;
    int m14E8;
    float m14EC;             // inferred: "YOffset"
    Em302KrakenMp* m14F0; // inferred: the kraken
    CharaTask* m14F4;        // inferred: target character
    HitInfo_unk* m14F8;      // inferred: "SwingSkillId"
    HitInfo_unk* m14FC;      // inferred: "PoundSkillId"
    int m1500;
    gs::WarpPoint* m1504;   // inferred: "BasePoint"
    unsigned char m1508;
    int m150C;
    atn::EfpFile m1510; // inferred: "/effect/ef_bd006.efp"
    ResHandle m151C;          // inferred: debug menu group
    int m1520;                // inferred: "DebugDisp"
    int m1524;
};

#endif
