#ifndef GAME_EM209SMALLGOLEM_H
#define GAME_EM209SMALLGOLEM_H

#include "atn/Color4f_unk.h"
#include "atn/LH_Binary.h"
#include "game/EnemyTask.h"
#include "game/ResHandle.h"

// inferred from __vt__15Em209SmallGolem (0x80786B18); layout from the constructor (0x802CCFD8)
class Em209SmallGolem : public EnemyTask {
public:
    void fn_802CFAE4();
    Em209SmallGolem(atn::Task* parent, EnemyInfo_unk* info); // 0x802CCFD8
    virtual ~Em209SmallGolem();                              // 0x802CD2E4
    virtual int vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual int vf1C(atn::Matrix3x4* mtx, struct ModelNodeDesc_unk* node);
    virtual void vf20();
    virtual void vf3C(HitMsg_unk* hit, int);
    virtual void vf40(HitMsg_unk* hit);
    virtual void vf50();
    virtual void vf54();
    virtual void vf80(const atn::Vector3& pos, const atn::Vector3& offset);
    virtual void vf84(int motion, float blend);
    inline void SetAppear_unk(const atn::Vector3&, const atn::Vector3&); // inferred: as Em316LastLaser (name invented)
    virtual void vf98();
    virtual void vf9C(int arg);
    virtual void vfEC();

    void fn_802CF054(); // inferred: moves toward the target
    inline void FaceTarget_unk();
    inline void SetState_unk(int state);
    inline void StartRevive_unk(CharaTask* by);
    void fn_802CF3AC();
    void fn_802CFB24();
    void fn_802CF728(); // inferred: state of the revival

    atn::LH_Binary m14B0; // inferred: data file
    CharaTask* m14B8; // inferred: target
    int m14BC;
    int m14C0;
    int m14C4;
    int m14C8;
    atn::Vector3 m14CC;
    atn::Vector3 m14D8;
    atn::Vector3 m14E4;
    atn::Vector3 m14F0;
    atn::Color4f_unk m14FC; // inferred: "StoneColor" (starts as sColor0_unk)
    int m150C;
    int m1510; // inferred: motion id (0x407, Em209BigGolem 0x409)
    int m1514; // inferred: motion id (0x406, Em209BigGolem 0x408)
    float m1518;
    float m151C;
    int m1520;
    int m1524;
    atn::EfpFile m1528;
    atn::EfpFile m1534;
    chr::CharaData_unk* m1540; // inferred: own character data (m5C)
    chr::CharaData_unk* m1544; // inferred: "FriendsParam"
    unsigned char m1548; // inferred: "NoneRevive" is 0
    unsigned char m1549;
    CharaTask* m154C;
    ResHandle m1550; // inferred: debug menu group
    int m1554;
};

#endif
